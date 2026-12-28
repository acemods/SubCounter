# Changelog

All builds are in [`builds/`](../builds). Source snapshots for most versions are in the git history.

## v15.2
- Settings → Notifications: *Claude usage passes 80% / 95%* is renamed **AI usage (Claude / Codex) passes 80% / 95%**, since it covers both. Your choice carries over.

## v15.1
- **Find sensors didn't find the Codex sensors.** Codex-LB Rates names its sensors after your account ("you@example.com 5h remaining", "… Weekly resets"), with no "Codex" in the name. Find sensors now also recognises them by what they are: a "5h / Weekly remaining" percentage, a "… resets" countdown, or any sensor with a `resets_at` time
- Reset countdowns written out as text ("6d 5h", "2h 14m") are understood when there's no exact reset time

## v15.0
- **Codex (ChatGPT) usage limits alongside Claude.** The Claude app is now **AI usage**. With both set up, the board shows a block for each with 5-hour and weekly bars and reset times. With one, it keeps the two big gauges. The numbers come from the **Codex-LB Rates** integration in Home Assistant. It reports % left; the board shows % used, like Claude (a setting turns this off).
- Find sensors finds and picks the Codex sensors too, preferring the "% left" ones and the 5-hour and weekly windows
- Reset times: uses the exact time a countdown sensor keeps in its `resets_at` attribute, or the % sensor's own if no reset sensor is chosen
- Pop-ups and phone notifications at 80% / 95% for Codex too; the idle clock shows a line for each service
- Dashboard: the card becomes **AI usage**, with both services and a graph for either (Claude / Codex buttons)
- `/debug` shows a line for each service. Existing Claude settings and history carry over

## v14.9
- **Screen paused for about half a second every 10 minutes.** Saving the Home Assistant rooms' and Claude usage history wrote each file while holding the lock the screen and web pages also need. The readings are now copied first and the files written after letting go of it. The check for readings older than 31 days now runs once a day instead of every time.

## v14.8
- **New Claude app: your Claude usage limits.** Shows how much of your Claude plan's 5-hour session and weekly limits you've used, as two gauges with reset countdowns (green, amber from 80%, red from 95%). The numbers come from a Claude usage integration in Home Assistant, so your Claude sign-in never goes on the board. See [Claude usage](CLAUDE-USAGE.md).
- Find sensors also finds the Claude usage sensors and picks the right four
- A pop-up on the board when a limit passes 80% and 95%, and an optional phone notification (ntfy)
- Claude usage takes a turn on the idle clock's bottom line
- Dashboard: a **Claude usage** card with bars, reset times and a 24 h / 7 day / 30 day graph. A reading is saved every 10 minutes and kept 31 days
- `/debug` shows the latest Claude usage reading
- Menu: the Claude tile is on page 2, so Device is now on page 2 and Summary on page 3

## v14.7
- **Adding more Home Assistant sensors was awkward.** Find sensors only filled empty rows with sensors that weren't used yet, and the boxes only suggested sensors matching what was already typed. Find sensors now shows **every** temperature and humidity sensor in Home Assistant with a tick box (rooms you already have show their room name). Tick to add a room, untick to remove it.
- The sensor boxes become dropdowns after Find sensors, showing each sensor's current reading and ID, so identical-looking sensors can be told apart
- **×** next to a room removes it
- Up to **10 rooms** (was 6), and Find sensors lists up to 100 sensors (was 40)
- Find sensors only ticks sensors automatically the first time (no rooms yet), and then only devices with both temperature and humidity, so NAS disk temperatures and the like aren't added unasked

## v14.6
- **Room graphs on the dashboard.** The Home card now has a graph of each room's temperature or humidity over the last 24 hours, 7 days or 30 days. Hover over it, or touch it on a phone, to see the readings at any time. Below the graph is each room's lowest and highest reading over that period.
- The board saves a reading from each room every 10 minutes and keeps 31 days (about 36 KB a room). Renaming a room keeps its history; changing its sensors starts a new one, and the old file is removed.
- `/debug` shows how much of the board's storage is used

## v14.5
- **Idle clock: rooms cut off.** The Home Assistant line at the bottom only fitted two rooms. The rooms are now shown as many as fit at a time, taking turns every 4 seconds. A rain warning, when rain is on the way, is one of the turns.

## v14.4
- **Monthly card: last month was blank.** Last month's figure needed history going back to the start of that month. A channel added part-way through the month (or a board that started part-way through) got "–" all month. It now shows the growth from when its history began, marked with \* and a note saying the date.
- **Last month would have vanished around the 10th of every month:** history was kept for 40 days, but on the 31st last month's start is about 61 days back. History (subscribers and views) is now kept for 70 days. This only fixes things from now on, since older history was already trimmed.
- The board's 1st-of-the-month recap still only uses whole months

## v14.3
- **New Home app: room temperature and humidity from Home Assistant.** Settings → Home Assistant: paste your HA address and a long-lived access token, press **Find sensors**, and the board fills in a room for each sensor device it finds. It asks HA for the readings once a minute over your home network. Shown on the board (Home tile on the second menu page), on the idle clock and in a **Home** card on the dashboard. See [Home Assistant](HOME-ASSISTANT.md).
- The token is stored as a secret: it's left out of settings backups unless you include keys
- `/debug` shows when Home Assistant last answered

## v14.2
- **Fixes v14.1, which couldn't get online.** The networking code added in v14.1 brought in a different meaning for one setting name (`INADDR_NONE`): to the Wi-Fi code it means "get an address from the router" (0.0.0.0), but the new code defines it as 255.255.255.255. So the board asked for the address 255.255.255.255, appeared connected, and couldn't reach anything (empty main screen, no dashboard). The Wi-Fi code now asks for an automatic address explicitly.
- Everything from v14.1 is included (below).

## v14.1 (withdrawn: don't install it)
- **10-second freezes when a browser stopped loading a page:** the network library retries a stalled send 10 times with a 1-second wait each, so the 2.5 s limit in v14.0 didn't take effect. Pages and data are now sent by the board's own routine with a hard limit (2.5 s; 4 s for the dashboard page itself), and a browser that's gone is dropped straight away.
- `/debug`: **"Lowest memory noticed"**, with when and what the board was doing (to track down the occasional very low reading), and how many times the dashboard page was sent in full versus reused from the browser's saved copy

## v14.0
- **Memory nearly ran out when the dashboard refreshed:** the dashboard's data (counts, views, recent uploads, comments, latest-video tracking, summary...) was built in memory all at once before sending: about 50 KB with 10 channels, more with two browsers open. It's now built and sent one channel at a time, which needs about 10 KB.
- **Shorter waits:** a browser that stops collecting a page (a phone locking, a tab in the background) now holds the board up for 2.5 s at most, instead of 5 s per piece (which added up to 10 s or more).

## v13.9
- **GitHub update failing with "Download failed (-1)":** the installer now closes the board's other connections first to free memory, and tries once more if it still can't connect. (If an update ever fails this way, uploading the APP-ONLY file on the Update page always works.)
- **Long freezes (up to ~2 minutes) from the dashboard graphs:** the dashboard re-asked for every graph's history on each 1-minute refresh, abandoning the requests still in flight, and the board kept waiting 5 s per piece for a browser that had gone. Graph history is now kept by the browser (2 min for subscribers, 10 min for views), and the board stops sending as soon as a browser goes away or stops reading.

## v13.8
- **Faster history reading:** the saved subscriber and views history is now read 1 KB at a time instead of 8 bytes at a time. Dashboard graphs load faster (one load had taken 7 s) and the growth figures the board works out every 2 minutes take less time.
- `/debug`: new-subscriber alerts are labelled "alert shown (not a freeze)" instead of looking like 4-second freezes

## v13.7
- **Arrange by dragging:** in Arrange mode the cards become small tiles you press and drag into place, with a mouse or a finger (phones and tablets too). The side column steps aside while you arrange. The up/down arrows are gone.

## v13.6
- **Sort and Arrange the channel cards** on the dashboard. Sort by My order, Most subscribers, Fastest growing (24 h) or Newest upload. **Arrange** sets My order: drag cards on a computer or use the ↑ ↓ arrows on a phone, then Done. YouTube and Twitch can be mixed, and the order is saved on the board so every device shows the same. (The board's swipe order, "your channel" and the race are unchanged.)

## v13.5
- **Dashboard loads faster and the board freezes less:** the page is now sent gzip-compressed (37 KB down to 12.5 KB), and your browser keeps a copy and reuses it until the firmware changes (the board just answers "not changed"). Sending the full page used to hold up the board for 0.6 - 1.4 s on every visit, and for 10 s when a phone went to sleep half-way through loading.
- Developers: `a12z_dashgz.ino` is generated by `tools/gen_dashgz.py` (see BUILDING)

## v13.4
- **Recent uploads table sticking out of the card** (with the new earnings column, or with the browser zoomed in): fixed. The table now fits the card it's in rather than the screen: Likes % is hidden when the card is narrow, thumbnails shrink and then hide on very narrow cards, and anything left over scrolls sideways inside the card

## v13.3
- **Recent uploads:** a new **Est. £** column with each video's estimated earnings (a range, from its views and your rate in settings); sortable like the others. On phones the Likes % column is hidden and thumbnails are smaller so it fits.
- **Latest comments:** click a comment to open it on YouTube, shown at the top of that video's comments. (Comments are re-fetched every 30 minutes, so the links appear after the next refresh.)

## v13.2
- **Estimated earnings** for YouTube channels on the dashboard: a 30-day range on each card, and today / 7 days / 30 days / lifetime when you tap it. Worked out from views at an adjustable rate per 1,000 views (default £0.20–£3.50), like Social Blade. Settings → Display: on/off, currency (£, $, €) and the low/high rate. No extra API quota.

## v13.1
- Dashboard on phones: the graph buttons (7 / 30 days, Subscribers / Views) and **Download CSV** now wrap onto a second line inside the card instead of sticking out of it

## v13.0
- **Channel views over time** (YouTube): the board now saves each channel's total views as YouTube updates them. Each card gets a blue **Views** row (today, 24 h, 7 days, 30 days) and the graph gets a **Subscribers / Views** switch. New **Most viewed · 24 h** card in the side column. No extra API quota: the views come with the subscriber counts the board already fetches.
- **Latest video tracker for every channel:** each YouTube card shows its newest video's views (if under a week old), views per hour right now, views in the last 24 hours, and how it compares with that channel's usual video (the middle of its last 10 uploads), with a small graph. Uses the existing 10-minute latest-video check, so no extra quota. Saved on the board across restarts.
- Docs: new dashboard pictures

## v12.9
- **Dashboard sometimes unreachable until you touched the board:** fixed by turning off Wi-Fi power saving. With it on, the board could stop answering incoming connections while idle. (It's mains powered, so the saving wasn't worth it.)
- **YouTube failing with error -1 after a long time running:** album art used to get a new block of memory for every Spotify track and free the last one, which over a night broke memory into pieces too small for a secure connection. It now uses one buffer, reserved the first time Spotify shows art, for every track.
- **Safety net:** if secure connections keep failing because memory is too fragmented, the board restarts itself to clear it (after 30 min up, and only when nobody has touched it for a minute). Nothing is lost.
- `/debug` shows why the board last started

## v12.8
- **Recent uploads went missing:** fixed. They were only kept in memory, fetched 3 minutes after start-up, and if a fetch failed the board waited 6 hours before trying again, so after a restart (or a failed fetch) the section didn't show. They're now saved on the board and shown straight away after a restart, fetched a minute after start-up on a fresh board, and retried within 10 minutes if anything fails.
- **Thumbnails** in the Recent uploads table, with how long ago each video went up; titles can wrap to two lines

## v12.7
- **This morning** card on the dashboard: each new video now shows its thumbnail, title, channel and when it went up (click to watch)
- Docs: picture of the board's daily summary screen

## v12.6
- **Daily summary on the dashboard:** a **This morning** card at the top of the side column keeps the day's summary all day: every channel's growth in the 24 hours before (with YouTube/Twitch logos when mixed), where your channel ranked, and that day's new videos with links. Saved on the board, so it survives a restart. Follows the All / YouTube / Twitch filter.
- **Summary tile** on the board's home menu (swipe left, next to Device) opens the summary any time
- **Summary time setting:** Settings → Alerts → *Daily summary on the board*: pick the hour, or Off (was always 9 am). Outside the morning the board says "Good afternoon!" or "Good evening!" instead.
- Docs: new dashboard and home menu pictures

## v12.5
- **Platform logos on the board's leaderboards:** when you follow both YouTube and Twitch channels, the leaderboard and the tall portrait leaderboard show a small YouTube or Twitch logo by each name (handy when someone is on both). Left out when everything is one platform.
- Docs: new leaderboard picture; colour theme pictures redrawn with the logos

## v12.4
- **Device screen stuck on "Checking...":** fixed. The screen waited for the check's timestamp to change, which never happened if the board's clock wasn't set yet, and had no time limit. It now waits for the check itself to finish (worked or not), and gives up after 30 s with "No reply - weak Wi-Fi? Tap to try again".
- A check you ask for (on the board or the Update page) now runs before the board's other background jobs, instead of waiting behind Spotify, weather and so on
- `/debug` shows whether the clock is set and the result of the last update check

## v12.3
- **Settings page cut off part-way down:** fixed. The page (20-30 KB) used to be built in memory in one piece before sending; when memory was tight the end of it was silently dropped. It's now sent in 1 KB pieces as it's built. The dashboard's data and the settings backup are sent the same way.

## v12.2
- **More reliable fetching:** each secure connection needs about 40 KB of memory in one piece. When memory is tight the board now closes its other kept-open connections (Twitch, Spotify, GitHub) before connecting, and if a request can't connect at all it frees memory and tries once more straight away instead of showing an error until the next refresh
- Clearer error messages: "Board low on memory", "YouTube didn't answer in time - weak Wi-Fi?" or "Can't reach YouTube - Wi-Fi or DNS", instead of always blaming DNS/firewall
- `/debug` now names the web page behind a slow moment and lists the last 12 failed internet requests with the error code and free memory at the time

## v12.1
- **Diagnostics page** at `http://subcounter.local/debug`: uptime, free memory, Wi-Fi signal, what the network task is doing, and a log of any moment the screen froze for more than 0.4 s and why. Added to track down a freeze some boards show for about a minute after start-up.

## v12.0
- New setting: **Updates → Check for updates at start-up** (on by default). Untick it and the start-up QR screen shows for 6 seconds without checking GitHub or waiting 20 seconds. The once-a-day background check still runs, so the home menu and dashboard still tell you when a new version is out.

## v11.9
- **Update check at start-up:** the QR-code screen you see after the board joins Wi-Fi now checks GitHub straight away. If a new version is out it says so and stays up for 20 seconds: tap **Install** to update there and then, or swipe / press BOOT to skip. Its button works now (before, it was just a picture until the board finished starting).

## v11.8
- Dashboard header uses the same **Creators** badge as the home-menu tile
- **Browser icon:** the dashboard, settings and update pages now have a tab/bookmark icon (SVG for modern browsers, PNG fallback at `/favicon.ico`), plus an `apple-touch-icon` for Add to Home Screen on phones
- Docs: dashboard screenshots updated

## v11.7
- The main home-menu tile is now **Creators**, with a half YouTube red, half Twitch purple badge (it used to say YouTube, which undersold Twitch)
- Docs: home menu and Device screen pictures updated

## v11.6
- Home menu: the page dots no longer overlap the IP address line at the bottom
- Docs: new screenshots of the dashboard (desktop and phone), compare chart, settings page, Wi-Fi scan, home menu and Device screen

## v11.5
- **YouTube / Twitch logos** next to the names in the subscriber race: on the board's Race screen, on the dashboard, and in the race settings (with a preview under the pickers, which are now grouped YouTube / Twitch)
- The dashboard leaderboard shows the logos too when it mixes YouTube and Twitch channels

## v11.4
- **Dashboard filter:** *All · YouTube · Twitch* buttons at the top (shown when you follow both). Everything follows the filter: last 24 hours, leaderboard, monthly table, channel cards and the compare chart; the race shows when both of its channels are in view. Your choice is remembered in that browser.

## v11.3
- Home menu back to **three big tiles** (YouTube, Weather, Spotify); **swipe left** for a second page with **Device** (room for more later). Page dots show where you are; a red dot means an update is waiting on the Device page.

## v11.2
- **Device screen** (long-press → Device): QR code to open the dashboard on your phone, IP address, version, and a **Check for update / Install** button right on the touch screen. The QR screen also shows for a few seconds at start-up.
- **Phone notifications** with the free ntfy app: milestones, went live, new records, overtakes, your video's view milestones (and optionally every new subscriber). Settings → Phone notifications, with a *Send a test notification* button.
- **Top videos:** new card (swipe up) ranking each channel's last 10 uploads by views per day; the dashboard has a sortable *Recent uploads* table (views, per day, likes %). Uses about 2 quota units per channel every 6 hours.
- **Colour themes** (Classic gold, YouTube red, Twitch purple, Ocean, Mint, High contrast) for the board and dashboard, plus **screen and night-clock brightness** sliders
- **Settings backup & restore:** download all settings as a file (optionally with passwords and keys) and restore them on a re-flashed or second board

## v11.1
- **Updates from GitHub:** the board checks `builds/latest/version.json` once a day. When there's a newer version it shows on the home menu, the dashboard header and the Update page, with a one-tap **Install** (downloaded straight from GitHub, size and MD5 checked). Optional: install automatically at 3 am (Settings → Updates).
- **Automatic builds:** a GitHub Actions workflow compiles the firmware on every change and can publish a Release with the three .bin files (Actions → Build firmware → Run workflow → tick "Make a release")

## v11.0
- **Background networking:** all internet requests now run in their own task, so touch, swipes, long-press, animations and the web pages stay smooth however slow the network is (no more freezes while Spotify, YouTube or Twitch answer)
- **Faster refreshes:** secure connections to YouTube, Twitch and Spotify are kept open and re-used for a short while instead of being set up for every request
- Spotify taps and swipes are sent in the background; Wi-Fi drop-outs no longer freeze the screen while reconnecting
- **Code split into files** (`firmware/SubCounter/a01_… a18_…`), see [BUILDING.md](BUILDING.md)

## v10.4
- **Fixed: stuck in the Spotify app.** When Spotify sign-in failed, the board retried every 3 s and froze briefly each time, so long-presses were missed. It now backs off (15 s, 30 s, 1 min … up to 5 min), polls every 6 s when paused, and uses shorter timeouts.
- **Hold BOOT for about 1 second** to open the home menu from anywhere (3 seconds is still setup mode)
- The Spotify screen shows the error with "Check Spotify in settings / Hold BOOT 1 s for the menu"
- Spotify and Twitch secret boxes no longer get a saved password auto-filled into them by the browser

## v10.3
- Fixed a stray "Â" in the home menu between the IP address and subcounter.local (now a proper · dot)

## v10.2
- **Twitch has its own section in settings** with its own channel box: type just the name (e.g. `shroud`); pasted `twitch.tv/…` links work too
- Twitch lines from the old mixed list move across automatically; a Twitch link pasted in the YouTube box is moved over on save
- Twitch app details fold away once saved; settings hint now says `https://localhost` (Twitch requires https)

## v10.1
- **Fixed: the settings PIN couldn't be set.** The PIN box was below the Save button, outside the form, so it was never sent. Everything is now in one form.
- PIN now has a *Type it again* box (must match, at least 4 characters); nothing is saved if they don't match
- **Settings page reorganised:** jump links at the top, then Channels, Display, Alerts, Weather, Spotify, Motion, Wi-Fi, Security; a Save button that stays at the bottom of the screen; firmware version and update link at the end
- Spotify app details fold away once set up; Connect / Disconnect and motion calibration sit in their own sections
- Saved Wi-Fi network names no longer get cut off

## v10.0
- **Version number shown everywhere:** start-up screen, home menu (top right), bottom of the settings page, update page ("Currently running v10.0") and the dashboard header
- One `FW_VERSION` setting in the code drives all of them

## v9.9
- **Twitch channels:** add `twitch.tv/name` to the channel list. Exact follower counts, live status with viewers, title and game, LIVE ring and went-live alerts, plus history, records, milestones and the monthly recap. Needs a free Twitch app (Client ID + Secret, see [TWITCH.md](TWITCH.md)).
- YouTube API key only required if you track YouTube channels
- New library: **PNGdec** (Twitch profile pictures are PNG)

## v9.8
- **Comments card** (swipe up): the 3 newest comments on each channel's latest video, also on the dashboard cards
- **Records card** (swipe up): best day, best week and (your channel) best video's first-day views, with a **NEW RECORD!** alert when your channel beats one
- **Monthly recap:** on the 1st, the 9 am summary becomes a recap of last month (your growth, your rank, top grower); the dashboard has a *Monthly* card (last month and this month so far)
- **Compare chart** on the dashboard: up to 4 channels on one chart (gained or % growth, 7 or 30 days) with hover details
- **CSV download** of subscriber history, per channel or for everything
- History now kept for 40 days (was 31) and tidied once a day instead of on every save

## v9.7
- **Went-live alert:** red flash with the channel's picture, stream title and viewer count, then the board switches to that channel. Can be turned off in settings.
- **Milestone countdown:** in the last 10% before a milestone, the main screen shows a gold progress bar and "32 to go to 5K!"; the dashboard card highlights it too
- **Settings PIN:** optional PIN for settings, Wi-Fi changes, Spotify and firmware updates (browser asks: user name `admin`, password = PIN). The dashboard stays viewable. Setup mode (hold BOOT 3 s) doesn't need it, so a forgotten PIN can be cleared.
- **Clearer labels:** dashboard leaderboard has *Subs* / *Today* headings, "Last 24 hours" explains it's rolling, the chip reads "Last 24 h", and the tall leaderboard marks the green numbers as *today*

## v9.6
- **LIVE badges:** when a channel is streaming, its profile picture gets YouTube's red ring and LIVE pill, on the board (main screen, overview, alerts) and on the dashboard (cards, race, leaderboard). The leaderboard on the board shows a LIVE tag next to the name.
- Live streams are spotted even when a Short or scheduled stream was posted after them (checks the newest 3 uploads)
- Live viewer counts refresh every 2 minutes, and the badge goes as soon as the stream ends
- Latest videos checked every 10 minutes (was 15)
- Dashboard: clicking a live channel's picture opens the stream; "1 days ago" now reads "1 day ago"

## v9.5
- **`http://subcounter.local`**: open the dashboard without knowing the IP address (iPhone, Mac, Windows 10/11; Android support varies)
- The board shows its IP address and `subcounter.local` for 5 seconds after joining Wi-Fi
- The home menu (long-press) shows the IP address at the bottom
- The board appears as **subcounter** in your router's device list

## v9.4
- **Dashboard layout:** on wide screens, Last 24 hours, Weather, Race and Leaderboard sit in a left column with the channel cards in a grid beside them (no more empty space next to the leaderboard). Tablets show the side cards in two columns above the channels; phones stack everything.
- Tighter leaderboard rows, bigger 7 / 30 day buttons, tidier phone header

## v9.3
- **Idle clock:** after 1–10 minutes with no touch, button press or movement (default 3), shows a large clock with date, weather, rain warning and your subscriber count. Picking the board up, touching it or pressing BOOT goes back to where you were. Skipped while Spotify is playing; the dim night clock still takes over overnight.
- Movement (picking up or nudging the board) now counts as using it

## v9.2
- Spotify: long titles and artist names scroll smoothly (flicker-free off-screen drawing)

## v9.1
- Spotify sign-in via an **https** redirect (Spotify's dashboard now rejects `http://127.0.0.1`)
- `spotify-callback/` relay page for GitHub Pages: one-click connect, forwards only to local-network addresses
- Redirect URI is now a setting

## v9
- **Wireless firmware updates** (`/update`), with app-image check and safe fallback
- **Home menu** (long-press) with apps:
  - **Weather** (Open-Meteo): clock, now, next hours, tomorrow, rain warning; town setting
  - **Spotify**: now playing with album art, progress, play/pause, skip, volume
- **New video tracker** for your own channel: views/hour, vs your usual 1st hour / 1st day, view milestone alerts
- Weather and tracker on the web dashboard
- New USB update file at 0xE000 (works after wireless updates)

## v8.5
- "Connect now" for any saved network; **Preferred** network

## v8.4
- **Scan for networks** button with signal bars; copies names exactly (curly apostrophes)

## v8.3
- **Multiple saved Wi-Fi networks** (up to 5), each with its own fixed IP/DNS/compat settings
- Automatic roaming after losing Wi-Fi for a minute; setup mode retries every 3 minutes

## v8.2
- Portrait detection fixed (uses the sensor's real long axis)

## v8.1
- Tall leaderboard orientation swapped

## v8
- Motion: shake to refresh, face-down sleep, portrait tall leaderboard, desk double-tap
- Milestone confetti (tiers), subscriber race with overtake alerts
- 9 am daily summary, night clock with dimming
- **Web dashboard** (`/`), JSON API; settings moved to `/settings`; motion calibration

## v7
- Readable U8g2 fonts, fewer items per card, 5-per-page leaderboard, accented characters
- First FULL image (0x0) alongside the APP-ONLY (0x10000) build

## v6
- Detail cards: overview with profile pictures, latest video (LIVE badge), growth, milestone
- Leaderboard; subscriber history on LittleFS; estimated live counts

## v5
- Up to 10 channels, swipe left/right, new-subscriber alerts, auto-switch
- Friendly "can't reach YouTube" error; 8.8.8.8 backup DNS

## v4
- Fixed MAC address showing as zeros on the failure screen

## v3
- Longer DHCP wait, automatic Wi-Fi 4 fallback, fixed IP option
- Moved to the 8 MB flash layout

## v2
- Real Wi-Fi failure reasons, cleaned-up pasted passwords, enterprise (username) Wi-Fi

## v1
- YouTube subscriber counter with Wi-Fi setup portal (`SubCounter-Setup`)

## FirstSketch
- Hello screen + demo counter to test the display, pins and backlight
