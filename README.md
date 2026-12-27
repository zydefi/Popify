[README.md](https://github.com/user-attachments/files/36879126/README.md)
# Popify 1.0


Adjust Spotify volume, pause or skip tracks without leaving your game. Popify is a lightweight Windows 10/11 x64 Spotify companion and desktop tray app for Spotify Free and Premium. Control music playback, view album artwork, track titles, artists, playback status, progress, elapsed and remaining time, and volume — all from one convenient popup.


<p align="center">
  <a href="https://github.com/zydefi/Popify/releases/download/v1.0/Popify-1.0-x64.zip">
    <img
      src="https://img.shields.io/badge/DOWNLOAD-13DB8A?style=for-the-badge&labelColor=101820"
      width="320"
      alt="DOWNLOAD"
    />
  </a>
  <br><br><br>
  <a href="https://github.com/zydefi/Popify/releases/download/v1.0/Popify-1.0-x64.zip">
    Download Popify
  </a>
  &nbsp;·&nbsp;
  <a href="https://github.com/zydefi/Popify/releases/tag/v1.0">
    View Releases
  </a>
  <br><br><br>
</p>




![Forest, Forest Blue, Studio, Cassette, Paper and Radar](Popify-1.0-Public-Source/docs/themes.png)

<details>
<summary>View all 54 themes</summary>

![All 54 built-in themes](Popify-1.0-Public-Source/docs/all-themes.png)

</details>

## Start here

Download **Popify-1.0-x64.zip** from Releases. Extract **Popify.exe** to a writable folder and run it. Start playback in the Spotify desktop app. Click the tray icon for settings. Popify starts quietly at Windows sign-in unless you switch that off under **Application**.

> **Windows SmartScreen notice** — Popify is currently unsigned. Windows may display a Microsoft Defender SmartScreen warning the first time you run it. The complete source code is available in this repository for inspection.

| Default shortcut | Action |
| --- | --- |
| Alt + Right | Play or pause |
| Alt + Left | Next track |
| Alt + Up / Down | Adjust Spotify volume by 3% |

Click a shortcut field and press a single key or a combination. Right-click to clear it. Shortcuts are global. A letter like Q can trigger Popify while you type or play. Windows and other apps may reserve some keys.

Change the volume step or assign previous track, show popup and copy track details. Playback controls work with popups disabled.

## Make it yours

- **Position & motion** — Choose one or all displays. Drag to move, pull a corner to resize. Adjust animation, fade and long-title scrolling or shrinking.
- **Appearance** — Pick from 54 themes and 8 layouts. Move and scale individual elements. Save RGB palettes, gradients, borders, corners and opacity.
- **Notifications** — Choose track changes, resume, pause, volume, connection and ten seconds left. Set each to 0.1–20 seconds or keep the popup visible.
- **Settings** — Search, switch language (English or Finnish), choose light or dark mode, check connection issues and import or export settings.

<details>
<summary>See the editor and settings</summary>

![Layout editor](Popify-1.0-Public-Source/docs/editor.png)

![Appearance](Popify-1.0-Public-Source/docs/appearance.png)

![Application](Popify-1.0-Public-Source/docs/application.png)

</details>

## When something needs attention

Popify explains common playback and audio problems and suggests what to try.

![Four example messages](Popify-1.0-Public-Source/docs/errors.png)

<details>
<summary>Performance tips · hover over an outlined exclamation mark in Settings</summary>

![All five performance tips together](Popify-1.0-Public-Source/docs/performance.png)

</details>

## How it works

Windows supplies track details and artwork through its media session. Popify adjusts Spotify alone through the Windows mixer. No extra login, developer credentials or analytics. Spotify playback restrictions still apply. Settings and a backup stay beside the executable.

**Performance** — One 20-second idle test with Spotify closed averaged 3.4 MiB private memory and a 19.3 MiB working set. No CPU time was measurable in that interval. Animation, scrolling and persistent popups on multiple screens can increase usage.

**Build** — Run `build.cmd` with Visual Studio C++ x64 tools and the Windows SDK installed. Output is `outputs/Popify.exe`.

Built 100% with AI. Independent project, unaffiliated with Spotify. Popify is provided "as is" without warranty of any kind. You use Popify entirely at your own risk. The author accepts no responsibility or liability for any loss, damage or other consequences arising from downloading, installing or using Popify.
