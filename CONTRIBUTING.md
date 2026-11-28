# Contributing to Warthog

Warthog is [ChupathingyCE](https://github.com/ChupathingyCE/chupathingyce)'s
console line: the original Xbox today, other consoles later
(docs/consoles.md). Fixes to the shared game code belong in ChupathingyCE
first; Warthog takes its main regularly (README, "Keeping in step with
ChupathingyCE").

## How changes flow

Code moves one way: ChupathingyCE -> Warthog. Warthog merges
ChupathingyCE, so a fix to the shared game, network or desktop code goes
to ChupathingyCE first and arrives here with the next merge. Pull
requests here are for console-specific changes only: `port/<console>/`, the
console build tools, and shared-code changes behind the console's define
(`HALO_XBOX_CONSOLE`) that leave the desktop builds unchanged.

Never commit, attach or link SDK files (Microsoft's, Sony's, Nintendo's:
headers, libraries, tools, d3d8ntpr.lib, xnet) or game data (maps, sounds,
movies, ui.map, disc images, keys). The SDK and the game are always the
user's own.

## Help wanted: Windows tooling

Milenko, the maintainer, doesn't use Windows, so Warthog builds on macOS
with OXDK and clang today (docs/building.md). We need someone to set up and
document the Windows side: a Visual Studio project or solution, or another
Windows build path; the official XDK and RDK tooling; XBDM and debugging on
a development kit; and a Windows CI job or build recipe. Coordinate in
#warthog-dev on the [Discord](https://discord.gg/chupathingy) before you
start, so the work isn't duplicated. The SDK rules below apply: describe
where the SDK's files go, never commit them.

## Getting involved

You don't have to write code to help.

- **Play and test.** New builds that need trying are in the Testing column of the [roadmap](https://github.com/orgs/ChupathingyCE/projects/1). Pick up the Testers role in the Discord to get pinged when one is ready.
- **Report bugs and share ideas** with the [bug report form](https://github.com/ChupathingyCE/chupathingyce/issues/new?template=bug.yml), or in #bug-reports and #ideas on the [Discord](https://discord.gg/chupathingy). New reports go into the roadmap's Inbox and get sorted each week.
- **Write code.** Issues labeled [good first issue](https://github.com/ChupathingyCE/chupathingyce/labels/good%20first%20issue) are small and self-contained, and each one says where to start. [help wanted](https://github.com/ChupathingyCE/chupathingyce/labels/help%20wanted) issues are a bit bigger. Ask in #dev on the Discord if you get stuck.
- **Host a server, make maps, or help run events.** Ask for the Server Hosts, Mappers or Game Night role in the Discord.

Contributors are credited in the release notes.

## Pull requests

- **Open them against `ChupathingyCE/chupathingyce`'s `main`.**
- One change per pull request, with how you tested it (which platforms you built and ran).
- The shared game protocol stays as it is, so cross-play keeps working: don't change how games are joined or what's sent on the wire. New networked features go on Delta, Chupathingy's own channel, falling back silently when the other side doesn't speak it.
- The 32-bit builds must stay byte-identical unless the change is meant for them: `tools/port_neutrality_check.py` checks it.
- Every pull request gets a quick check: the Linux build, the tests, the big-endian check and the 64-bit Linux server, plus each platform whose own files it changes. `ci-ok` must pass to merge. Merging goes through the merge queue, which builds the desktop platforms and Android on the merge result first. Every platform builds on `main` and before anything ships. See [docs/ci.md](docs/ci.md).
- Commit messages, pull requests and issues are public, and they're posted to the Chupathingy Discord.

## License

Chupathingy is licensed under the GNU GPL, version 3 or later (`GPL-3.0-or-later`, [LICENSE](LICENSE)). By opening a pull request, you agree that your contribution is under the same license, with the console SDK permission in [docs/license.md](docs/license.md#console-sdk-permission), so that it can also be built into Warthog.

- Changes to the files that stay CC0 (`docs/delta.md`, `port/linux/src/delta_wire.c`, `port/linux/src/delta_wire.h` and `port/linux/include/delta.h`) are under CC0 1.0, as those files are.
- Code or assets from somewhere else must be under a license that works with the GPL (MIT, BSD, zlib, Apache-2.0, CC0, SIL OFL for fonts, and so on), credited, with the license beside them (`port/third_party` for code). Say where they come from in the pull request.

## Using AI tools

You can use AI tools when you contribute. You're responsible for what you submit: understand every line, test it, and be able to explain it in review. Say in the pull request if a large part of it was generated. Pull requests that are mostly generated and untested will be closed.

## Versions

- **`0.MINOR.0`** is a major release, with a theme.
- **`0.MINOR.PATCH`** is a regular release, with features and fixes.
- **A letter after it** is a hotfix of that release: crash, security or network fixes only, no features. Letters start at `a`, in order: 0.7.5, then 0.7.5a, 0.7.5b.
- **1.0.0** comes once the game is feature-complete and stable on every platform.

Test builds are the `nightly` release and `-testing` tags, outside the numbering. The network version is separate from the release version: a hotfix changes it only when cross-play needs it.

## Bugs

Use [the bug report form](https://github.com/ChupathingyCE/chupathingyce/issues/new?template=bug.yml), or #bug-reports on the [Discord](https://discord.gg/chupathingy). Send your logs with it: [docs/help.md](docs/help.md#send-your-logs) says how.

## SDK and game files

Warthog never provides SDK or game files. Don't commit, attach or link
Microsoft's (or any console maker's) SDK headers, libraries or tools, maps,
disc images or other copyrighted game data.
