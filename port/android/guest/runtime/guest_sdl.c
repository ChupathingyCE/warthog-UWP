/*
GUEST_SDL.C

The SDL3 functions the platform layer calls (sdl_platform.c, xinput_sdl.c,
dsound_sdl.c), for the guest. SDL itself runs in the host; objects it
returns (windows, contexts, gamepads, audio streams) are 64-bit pointers
there, so the guest only ever sees small integer handles that the host maps
back (host_sdl.c). Events are written by SDL straight into the guest's
buffer: SDL_Event has the same 128-byte layout in both ABIs for every event
type that carries no pointer, which covers all the platform layer reads.
*/

/* before SDL: musl's alloca.h must come first */
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>
#include <sys/stat.h>
#include <SDL3/SDL.h>

#include "guest_host.h"

/* guest/runtime/guest_gl.c (generated) */
SDL_FunctionPointer guest_gl_get_proc_address(const char *name);

bool SDL_Init(SDL_InitFlags flags)
{
	return host_sdl_init(flags) != 0;
}

bool SDL_SetHint(const char *name, const char *value)
{
	return host_sdl_set_hint(name, value) != 0;
}

const char *SDL_GetError(void)
{
	static __thread char buffer[256];

	host_sdl_get_error(buffer, sizeof(buffer));
	return buffer;
}

const char *SDL_GetScancodeName(SDL_Scancode scancode)
{
	static __thread char buffer[64];

	host_sdl_scancode_name((int)scancode, buffer, sizeof(buffer));
	return buffer;
}

SDL_Scancode SDL_GetScancodeFromName(const char *name)
{
	return (SDL_Scancode)host_sdl_scancode_from_name(name);
}

Uint64 SDL_GetTicks(void)
{
	return (Uint64)host_sdl_ticks();
}

Uint64 SDL_GetPerformanceCounter(void)
{
	struct timespec now;

	clock_gettime(CLOCK_MONOTONIC, &now);
	return (Uint64)now.tv_sec * 1000000000ULL + (Uint64)now.tv_nsec;
}

Uint64 SDL_GetPerformanceFrequency(void)
{
	return 1000000000ULL;
}

void *SDL_LoadFile(const char *file, size_t *size)
{
	FILE *input = fopen(file, "rb");
	long length;
	unsigned char *contents;

	if (!input)
		return NULL;
	if (fseek(input, 0, SEEK_END) != 0 || (length = ftell(input)) < 0 || fseek(input, 0, SEEK_SET) != 0)
	{
		fclose(input);
		return NULL;
	}
	contents = malloc((size_t)length + 1);
	if (!contents || fread(contents, 1, (size_t)length, input) != (size_t)length)
	{
		free(contents);
		fclose(input);
		return NULL;
	}
	fclose(input);
	contents[length] = 0;
	if (size)
		*size = (size_t)length;
	return contents;
}

SDL_ThreadID SDL_GetCurrentThreadID(void)
{
	return (SDL_ThreadID)host_sdl_thread_id();
}

void SDL_free(void *memory)
{
	free(memory);
}

/* ---------- the clipboard (internet play's invite links, sdl_platform.c) */

bool SDL_SetClipboardText(const char *text)
{
	return host_sdl_set_clipboard_text(text) != 0;
}

char *SDL_GetClipboardText(void)
{
	char buffer[1024];

	host_sdl_get_clipboard_text(buffer, sizeof(buffer));
	return strdup(buffer);
}

bool SDL_ShowAndroidToast(const char *message, int duration, int gravity, int xoffset, int yoffset)
{
	return host_sdl_show_toast(message, duration, gravity, xoffset, yoffset) != 0;
}

/* ---------- a message for the player (sdl_platform.c): the host's own window */

bool SDL_ShowSimpleMessageBox(SDL_MessageBoxFlags flags, const char *title, const char *message, SDL_Window *window)
{
	(void)window;
	return host_sdl_show_simple_message_box((unsigned int)flags, title, message) != 0;
}

bool SDL_ShowMessageBox(const SDL_MessageBoxData *data, int *answer)
{
	unsigned int flags[8], texts[8];
	int ids[8];
	int index, chosen;

	if (!data || data->numbuttons < 0 || data->numbuttons > 8)
		return false;
	for (index = 0; index < data->numbuttons; index++)
	{
		flags[index] = (unsigned int)data->buttons[index].flags;
		ids[index] = data->buttons[index].buttonID;
		texts[index] = (unsigned int)(uintptr_t)data->buttons[index].text;
	}
	chosen = host_sdl_show_message_box((unsigned int)data->flags, data->title, data->message, data->numbuttons,
		flags, ids, texts);
	if (answer)
		*answer = chosen;
	return chosen != -1;
}

/* ---------- the web browser (the game list's profile) */

bool SDL_OpenURL(const char *url)
{
	return host_sdl_open_url(url) != 0;
}

int SDL_strncasecmp(const char *first, const char *second, size_t length)
{
	for (; length; length--, first++, second++)
	{
		int a = (unsigned char)*first, b = (unsigned char)*second;

		if (a >= 'A' && a <= 'Z')
			a += 'a' - 'A';
		if (b >= 'A' && b <= 'Z')
			b += 'a' - 'A';
		if (a != b || !a)
			return a - b;
	}
	return 0;
}

void SDL_Delay(Uint32 milliseconds)
{
	struct timespec duration;

	duration.tv_sec = milliseconds / 1000;
	duration.tv_nsec = (long)(milliseconds % 1000) * 1000000L;
	nanosleep(&duration, NULL);
}

/* ---------- video */

SDL_Window *SDL_CreateWindow(const char *title, int width, int height, SDL_WindowFlags flags)
{
	return (SDL_Window *)host_sdl_create_window(title, width, height, (long long)flags);
}
#ifdef HALO_XBOX_UWP
void SDL_DestroyWindow(SDL_Window *window)
{
	host_sdl_destroy_window((unsigned int)window);
}
#endif

bool SDL_GetWindowSizeInPixels(SDL_Window *window, int *width, int *height)
{
	int w = 0, h = 0;

	host_sdl_window_size_in_pixels((unsigned int)window, &w, &h);
	if (width)
		*width = w;
	if (height)
		*height = h;
	return true;
}

bool SDL_SetWindowRelativeMouseMode(SDL_Window *window, bool enabled)
{
	return host_sdl_set_relative_mouse((unsigned int)window, enabled) != 0;
}

bool SDL_GL_SetAttribute(SDL_GLAttr attribute, int value)
{
	return host_sdl_gl_set_attribute((int)attribute, value) != 0;
}

SDL_GLContext SDL_GL_CreateContext(SDL_Window *window)
{
	return (SDL_GLContext)host_sdl_gl_create_context((unsigned int)window);
}
#ifdef HALO_XBOX_UWP
bool SDL_GL_DestroyContext(SDL_GLContext context)
{
	host_sdl_gl_destroy_context((unsigned int)context);
	return true;
}
#endif

bool SDL_GL_MakeCurrent(SDL_Window *window, SDL_GLContext context)
{
	return host_sdl_gl_make_current((unsigned int)window, (unsigned int)context) != 0;
}

bool SDL_GL_SetSwapInterval(int interval)
{
	return host_sdl_gl_set_swap_interval(interval) != 0;
}

bool SDL_GL_SwapWindow(SDL_Window *window)
{
	return host_sdl_gl_swap_window((unsigned int)window) != 0;
}

SDL_FunctionPointer SDL_GL_GetProcAddress(const char *name)
{
	return guest_gl_get_proc_address(name);
}

/* ---------- events */

bool SDL_PollEvent(SDL_Event *event)
{
	SDL_Event scratch;

	return host_sdl_poll_event(event ? event : &scratch) != 0;
}

/* (the dedicated server's, which has no window and never runs on Android:
SDL_PollEvent pumps the host's events itself) */
void SDL_PumpEvents(void)
{
}

int SDL_PeepEvents(SDL_Event *events, int count, SDL_EventAction action, Uint32 first, Uint32 last)
{
	(void)events;
	(void)count;
	(void)action;
	(void)first;
	(void)last;
	return 0;
}

/* ---------- gamepads */

bool SDL_HasGamepad(void)
{
	unsigned int ids[16];

	return host_sdl_get_gamepads(ids, 16) > 0;
}

SDL_JoystickID *SDL_GetGamepads(int *count)
{
	unsigned int ids[16];
	int found = host_sdl_get_gamepads(ids, 16);
	SDL_JoystickID *result = malloc((found + 1) * sizeof(SDL_JoystickID));
	int index;

	if (!result)
		return NULL;
	for (index = 0; index < found; index++)
		result[index] = ids[index];
	result[found] = 0;
	if (count)
		*count = found;
	return result;
}

SDL_Gamepad *SDL_OpenGamepad(SDL_JoystickID id)
{
	return (SDL_Gamepad *)host_sdl_open_gamepad(id);
}

SDL_Gamepad *SDL_GetGamepadFromID(SDL_JoystickID id)
{
	return (SDL_Gamepad *)host_sdl_gamepad_from_id(id);
}

Sint16 SDL_GetGamepadAxis(SDL_Gamepad *gamepad, SDL_GamepadAxis axis)
{
	return (Sint16)host_sdl_gamepad_axis((unsigned int)gamepad, (int)axis);
}

bool SDL_GetGamepadButton(SDL_Gamepad *gamepad, SDL_GamepadButton button)
{
	return host_sdl_gamepad_button((unsigned int)gamepad, (int)button) != 0;
}

SDL_GamepadType SDL_GetGamepadType(SDL_Gamepad *gamepad)
{
	return (SDL_GamepadType)host_sdl_gamepad_type((unsigned int)gamepad);
}
#ifdef HALO_XBOX_UWP
Uint16 SDL_GetGamepadVendor(SDL_Gamepad *gamepad)
{
	return (Uint16)host_sdl_gamepad_vendor((unsigned int)gamepad);
}
Uint16 SDL_GetGamepadProduct(SDL_Gamepad *gamepad)
{
	return (Uint16)host_sdl_gamepad_product((unsigned int)gamepad);
}
SDL_JoystickID SDL_GetGamepadID(SDL_Gamepad *gamepad)
{
	return (SDL_JoystickID)host_sdl_gamepad_id((unsigned int)gamepad);
}
#endif

bool SDL_RumbleGamepad(SDL_Gamepad *gamepad, Uint16 low, Uint16 high, Uint32 milliseconds)
{
	return host_sdl_rumble_gamepad((unsigned int)gamepad, low, high, milliseconds) != 0;
}

/* ---------- audio */

/* the 32-bit build plays on the system's output alone: it lists no
outputs to choose (Audio Setup's Output Device shows only the default), so
every audio.device name falls to the default and its stream, opened once,
is never closed (dsound_sdl.c) */
SDL_AudioDeviceID *SDL_GetAudioPlaybackDevices(int *count)
{
	SDL_AudioDeviceID *result = malloc(sizeof(SDL_AudioDeviceID));

	if (result)
		result[0] = 0;
	if (count)
		*count = 0;
	return result;
}

const char *SDL_GetAudioDeviceName(SDL_AudioDeviceID device)
{
	(void)device;
	return NULL;
}

/* (no names, as above: audio.hrtf = "auto" cannot tell headphones here, and
leaves the rendering off; "on" turns it on) */
SDL_AudioDeviceID SDL_GetAudioStreamDevice(SDL_AudioStream *stream)
{
	(void)stream;
	return 0;
}

void SDL_DestroyAudioStream(SDL_AudioStream *stream)
{
#ifdef HALO_XBOX_UWP
	host_sdl_destroy_audio_stream((unsigned int)stream);
#else
	(void)stream;
#endif
}

SDL_AudioStream *SDL_OpenAudioDeviceStream(SDL_AudioDeviceID device, const SDL_AudioSpec *spec,
	SDL_AudioStreamCallback callback, void *userdata)
{
	return (SDL_AudioStream *)host_sdl_open_audio_stream(device, spec, (unsigned int)callback,
		(unsigned int)userdata);
}

bool SDL_PutAudioStreamData(SDL_AudioStream *stream, const void *data, int length)
{
	return host_sdl_put_audio_stream_data((unsigned int)stream, data, length) != 0;
}

bool SDL_ResumeAudioStreamDevice(SDL_AudioStream *stream)
{
	return host_sdl_resume_audio_stream_device((unsigned int)stream) != 0;
}

#ifdef HALO_XBOX_UWP
SDL_InitFlags SDL_WasInit(SDL_InitFlags flags)
{
	return (SDL_InitFlags)host_sdl_was_init(flags);
}

bool SDL_InitSubSystem(SDL_InitFlags flags)
{
	return host_sdl_init(flags) != 0;
}

SDL_AudioDeviceID *SDL_GetAudioRecordingDevices(int *count)
{
	return SDL_GetAudioPlaybackDevices(count);
}

int SDL_GetAudioStreamData(SDL_AudioStream *stream, void *data, int length)
{
	return host_sdl_get_audio_stream_data((unsigned int)stream, data, length);
}

int SDL_GetAudioStreamAvailable(SDL_AudioStream *stream)
{
	return host_sdl_get_audio_stream_available((unsigned int)stream);
}

bool SDL_ClearAudioStream(SDL_AudioStream *stream)
{
	return host_sdl_clear_audio_stream((unsigned int)stream) != 0;
}

bool SDL_PauseAudioStreamDevice(SDL_AudioStream *stream)
{
	return host_sdl_pause_audio_stream_device((unsigned int)stream) != 0;
}
#endif

#ifdef HALO_XBOX_UWP
void SDL_SetLogOutputFunction(SDL_LogOutputFunction callback, void *userdata)
{
	(void)callback;
	(void)userdata;
}

void SDL_SetLogPriority(int category, SDL_LogPriority priority)
{
	(void)category;
	(void)priority;
}

SDL_PropertiesID SDL_GetWindowProperties(SDL_Window *window)
{
	(void)window;
	return 0;
}

bool SDL_GetBooleanProperty(SDL_PropertiesID props, const char *name, bool default_value)
{
	(void)props;
	(void)name;
	return default_value;
}

float SDL_GetFloatProperty(SDL_PropertiesID props, const char *name, float default_value)
{
	(void)props;
	(void)name;
	return default_value;
}

int SDL_GetVersion(void) { return SDL_VERSION; }
const char *SDL_GetCurrentVideoDriver(void) { return "windows"; }
const char *SDL_getenv(const char *name) { return getenv(name); }

bool SDL_GetPathInfo(const char *path, SDL_PathInfo *info)
{
	struct stat status;

	if (stat(path, &status) != 0)
		return false;
	if (info)
	{
		memset(info, 0, sizeof(*info));
		info->type = S_ISREG(status.st_mode) ? SDL_PATHTYPE_FILE :
			S_ISDIR(status.st_mode) ? SDL_PATHTYPE_DIRECTORY : SDL_PATHTYPE_OTHER;
		info->size = (Uint64)status.st_size;
		info->modify_time = (SDL_Time)status.st_mtime * 1000000000;
		info->create_time = info->modify_time;
		info->access_time = (SDL_Time)status.st_atime * 1000000000;
	}
	return true;
}

char **SDL_GlobDirectory(const char *path, const char *pattern, SDL_GlobFlags flags, int *count)
{
	(void)path;
	(void)pattern;
	(void)flags;
	if (count)
		*count = 0;
	return NULL;
}
#endif
