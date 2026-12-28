# Using SubCounter

## Touch gestures

| Gesture | Creators | Weather | Spotify |
|---|---|---|---|
| Swipe left / right | Next / previous channel | – | Next / previous track |
| Swipe up | Next detail card | Next card | Volume +10% |
| Swipe down | Previous card → Leaderboard → Race | Previous card | Volume −10% |
| Tap | – | – | Play / pause |
| **Long-press (≈1 s)** | **Home menu** | **Home menu** | **Home menu** |

**Home menu:** three big tiles: **Creators** (your YouTube and Twitch channels), **Weather** and **Spotify**. **Swipe left** for the next page with **Device** (QR code, version, updates) and **Summary** (the daily summary, any time). Swipe, long-press or BOOT closes it.

![Home menu](images/home-menu.png)

**BOOT button:** short press = next channel (Creators) / next card (Weather) / play-pause (Spotify). **Hold for about 1 s = home menu** (handy if the screen isn't responding). Hold for 3 s = setup mode.

After 2 minutes untouched, each app returns to its main screen.

## YouTube cards

Swipe up from the main count:

1. **Overview:** profile picture, total views, video count, average views per video, year joined, country
2. **Latest video:** title, age, length, views, likes and comments, plus a red **LIVE** badge with viewer count while a stream is on. On *your* channel, for 48 hours after an upload, this becomes the **New video tracker** (views, views per hour, a graph, and a comparison with your usual uploads).
3. **Comments:** the 3 newest comments on the latest video (checked every 30 minutes)
4. **Growth:** gains today, over 7 days and over 30 days, plus the average per day
5. **Records:** best day and best week ever, and for your channel the best video's first-day views. When your channel beats one you get a **NEW RECORD!** alert (once a day at most).
6. **Top videos:** the last 10 uploads ranked by views per day (checked every 6 hours)
7. **7-day graph**
8. **Next milestone:** progress bar, how many to go, predicted date

The race can pit any two channels against each other, including YouTube vs Twitch; small YouTube / Twitch logos show which is which. (With the dashboard filter on *YouTube* or *Twitch*, the race only shows if both racers match.)

Swipe down from the main count for the **Leaderboard** (5 per page; swipe left or right for more), and again for the **Race**. Choose the two race channels in settings.

If you follow both YouTube and Twitch channels, each name on the leaderboard (and the tall portrait leaderboard) gets a small **YouTube** or **Twitch** logo, so you can tell apart someone who's on both. With only one platform the logos are left out to keep the names wide.

<img src="images/leaderboard.png" width="334" alt="Leaderboard with YouTube and Twitch logos">

### About the numbers

YouTube rounds public subscriber counts to 3 significant figures (e.g. 3,180 moves in steps of 10; 1.2M in steps of 10,000). With **Estimated live counts** on, the board estimates the count between steps from each channel's growth rate, and labels it **est.** Growth figures need a few hours of history first. The board records every channel hourly and keeps 31 days.

## LIVE badges

When a channel is streaming, its profile picture gets a red ring and a **LIVE** pill, just like on YouTube, on the board and on the dashboard. The leaderboard shows a LIVE tag next to the name. Streams are picked up within about 10 minutes of starting, and the badge goes within 2 minutes of them ending.

## Milestone countdown

In the last 10% of the way to a milestone (e.g. from 4,700 on the way to 5,000), the main screen shows a gold progress bar and "32 to go to 5K!" under the count. The dashboard card highlights it too.

## Today vs last 24 hours

- **Today** (leaderboard column, "Today" chips) counts from **midnight**, so it resets each night.
- **Last 24 hours** is **rolling**: everything since this time yesterday.

So at 9 am a channel can show +10 today but +30 in the last 24 hours. All gains move in YouTube's rounded steps, so +0 can mean "gained some, but not enough to tick over".

## Settings PIN

Settings → *Security* → type a PIN (4–12 characters) in both boxes → **Save & restart**. From then on your browser asks for it when you open Settings or Update: user name **admin**, password = your PIN (your browser can remember it). To change it, type a new one in both boxes; to turn it off, tick *Remove the PIN*. The dashboard stays open for anyone on your network to view. Forgotten it? Hold BOOT for 3 seconds: setup mode doesn't ask for the PIN, so you can clear or change it there.

## Device screen

Long-press for the home menu, **swipe left** to the second page and tap **Device**:
- a **QR code**: point your phone's camera at it to open the dashboard
- the board's IP address, `subcounter.local` and the version it's running
- **Check for update**, or **Install vX.Y** when a new version is out (a red dot on the Device tile means one is waiting)

Swipe, long-press or press BOOT to go back.

The same screen shows for a few seconds every time the board starts. It checks GitHub for new firmware straight away; if there is one, it stays up for 20 seconds so you can tap **Install** (any other touch or BOOT carries on as normal). You can turn this check off in Settings → **Updates** → *Check for updates at start-up*.

![Device screen](images/device-screen.png)

## Phone notifications

1. Install the free **ntfy** app (App Store / Google Play).
2. Settings → **Phone notifications**: type a topic name that's hard to guess (e.g. `subcounter-k3jx9q`) and pick which alerts you want.
3. In the ntfy app tap **+** and subscribe to the same topic.
4. Press **Send a test notification**, then **Save & restart**.

## Alerts

- **New subscribers:** the screen flashes with the channel and how many it gained
- **Milestones:** confetti; it rains for small milestones, and from 100K up it explodes from the middle
- **Overtake:** when one race channel passes the other
- **Went live:** a red flash with the channel, stream title and viewers; the board then switches to that channel (turn off in settings)
- **Your video hit 100 / 250 / 500 / 1K … views**

Alerts are skipped at night, when the board is face-down or on its side, and while Spotify is playing.

## Motion

| Movement | What happens |
|---|---|
| Shake | Refresh now |
| Face-down | Screen off (turn it back over to wake it) |
| Stand in portrait | Tall leaderboard (tick *flip* in settings if it's upside down) |
| Double-tap the desk | Next channel (exactly two knocks; typing is ignored) |

Each can be switched off in settings, and desk-tap sensitivity can be set to Low, Medium or High.

## Idle clock

After **3 minutes** with no touch, button press or movement (change it, or turn it off, in settings), the board shows a **large clock** with the date, the weather, any rain warning, your channel's count and your rooms from Home Assistant. It goes back to what you were looking at as soon as you touch it, press BOOT or pick it up. It doesn't appear while Spotify is playing, and overnight the dim night clock is used instead. Alerts still pop up over it.

## Daily summary and night clock

- **9 am** (or the time you pick in Settings → Alerts → *Daily summary on the board*, or Off): "Good morning!" with the top 3 growers since yesterday (your channel in gold) and how many new videos went up in the last day. It shows for 10 minutes; touch it to dismiss.

  <img src="images/summary-board.png" width="334" alt="Daily summary on the board">

- **Missed it?** Open it any time on the board: long-press → swipe left → **Summary**. Or look at the dashboard: the **This morning** card keeps that day's summary all day (every channel's growth in the 24 hours before, where you ranked, and each new video with its thumbnail, channel and when it went up). It's saved on the board, so it survives a restart.
- **1st of the month, summary time:** a recap of last month instead: your subscribers gained, your rank among your channels, and the top grower
- **Night** (default 23:00–07:00, adjustable): after a minute untouched, the screen dims to a large clock with your channel's count. Touch it to wake.

## Weather app

- **Now:** clock, temperature, conditions, high and low, and a blue rain warning if rain is likely within 3 hours
- **Next hours:** every 2 hours for the next 12, with rain chance
- **Tomorrow:** forecast, sunrise and sunset

## Home app

Room temperature and humidity from Home Assistant. Long-press → swipe left → **Home**. One or two rooms get big numbers; with more, there are three to a page (swipe up/down or press BOOT). Shake to refresh. Readings over 15 minutes old are greyed out. The rooms also appear on the idle clock and in a **Home** card on the dashboard, with a temperature and humidity graph for the last 24 hours, 7 days or 30 days. Setup: [Home Assistant](HOME-ASSISTANT.md).

## AI usage app

Your Claude and/or ChatGPT Codex 5-hour and weekly usage. With one service set up it shows two gauges, with when each resets. Green below 80%, amber from 80%, red from 95%. With both, a block for each with bars. Long-press → swipe to page 2 → **AI usage**. Shake or press BOOT to refresh. It also pops up when a limit passes 80% and 95%, takes a turn on the idle clock, and has a card with a graph on the dashboard. Setup: [Claude and Codex usage](CLAUDE-USAGE.md). If OpenAI has paused the Codex 5-hour limit, Codex shows just its weekly bar.

## Web dashboard

![Dashboard](images/dashboard.png)

Open **`http://subcounter.local`** (or `http://<board-ip>/`) on any device on the same network, or scan the QR code on the Device screen. The IP address is also at the bottom of the home menu:

The pages show the SubCounter badge as their browser tab icon, so they're easy to spot among your tabs and bookmarks. On a phone, use **Add to Home Screen** (Safari) or **Add to home screen / Install** (Chrome) and you'll get the same badge as an app icon.

- **This morning:** the board's daily summary, kept all day (follows the filter too)
- **Sort and Arrange** (top right): *Sort* the channel cards by **My order**, **Most subscribers**, **Fastest growing (24 h)** or **Newest upload** (remembered in that browser). Tap **Arrange** to set *My order*: the cards shrink to small tiles; press one and drag it where you want it (mouse or finger, the others slide out of the way), then **Done**. YouTube and Twitch cards can be mixed in any order, and the order is saved on the board, so every phone and computer shows the same. It doesn't change the board's own swipe order, which channel counts as yours, or the race.

  <img src="images/arrange.png" width="600" alt="Dragging a tile on a computer"> <img src="images/arrange-phone.png" width="220" alt="Dragging a tile on a phone">
- **All · YouTube · Twitch** buttons at the top (when you follow both): the side column, leaderboard, monthly table, channel cards and compare chart all follow the filter
- a side column with top growers in the last 24 hours, weather, race and leaderboard (above the channels on tablets and phones)
- a card for every channel: live (estimated) count, growth chips, milestone and ETA, a 7 or 30-day graph, and the latest video with thumbnail
- the new video tracker on your channel's card
- latest comments and records on each card
- a **Monthly** table (last month and this month so far). If the board only has history for part of last month, that figure is marked \* with the date it starts from
- a **Compare** chart: pick up to 4 channels and see gains (or % growth) over 7 or 30 days on one chart; hover for exact numbers
- **CSV downloads** of the history (each card, or everything from the Compare card)

  ![Compare chart](images/compare.png)

- **Recent uploads** on each YouTube card (tap the heading to open it): the last 10 videos with thumbnails and how long ago they went up, sortable by views, views per day, likes % or **estimated earnings** (the same rough range as the card, per video). The table fits the card: when the card is narrow the Likes % column is hidden, and on very narrow ones the thumbnails too. Refreshed every 6 hours and saved on the board, so they're there straight after a restart. A brand-new board fills them in about a minute after starting.

  <img src="images/recent-uploads.png" width="360" alt="Recent uploads with thumbnails">
- **Views** (YouTube channels): a blue row on each card with channel views gained **today**, in the last **24 h**, **7 days** and **30 days**, and a **Subscribers / Views** switch on the graph. A **Most viewed · 24 h** card in the side column ranks your channels by views gained. YouTube only updates a channel's total views every few hours, so these move in jumps; they're saved on the board as they change, and need a day or so of history before the numbers fill in. Twitch no longer gives out view totals, so this is YouTube only.
- **Latest video** tracker on every YouTube card (for videos under a week old): its views, how long since upload, views per hour right now, views in the last 24 hours, and how it compares with a usual video for that channel (the middle of its last 10 uploads), with a little graph. It uses the latest-video check the board already does every 10 minutes, so it costs no extra API quota. Your own channel's first 48 hours still get the more detailed **New video tracker**.

- **Latest comments** on each YouTube card: click one to open it on YouTube, highlighted at the top of the comments (Twitch has no comments).
- **Estimated earnings** (YouTube): under the Views row, a range for the last 30 days; tap it for today, 7 days, 30 days and lifetime. It's a rough guess worked out from views, like Social Blade's: views ÷ 1,000 × a rate per 1,000 views (default **£0.20 to £3.50**). YouTube doesn't publish what channels really earn, Shorts pay far less, a channel only earns once it's in the YouTube Partner Programme, and the lifetime figure assumes every view was paid, so treat it as a ballpark. Change the currency (£, $, €) and the rate, or turn it off, in Settings → Display.

  <img src="images/views-card.png" width="360" alt="Views row, estimated earnings and latest video tracker on a channel card">
- a green **Update** button in the header when a new version is out
- the colour of your chosen theme

On a phone everything stacks into one column:

<img src="images/dashboard-phone.png" width="320" alt="Dashboard on a phone">

Settings are at `/settings` (sections: YouTube, Twitch, Display, Alerts, Phone notifications, Weather, Spotify, Motion, Wi-Fi, Updates, Security, Firmware, Backup & restore), and updates at `/update`. The links at the top jump to each section:

<img src="images/settings.png" width="360" alt="Settings page">

## Colour themes

Settings → **Display** → **Colour theme** changes the accent colour on the board (headings, your channel, highlights, the milestone countdown) and on the dashboard. The brightness sliders are in the same section.

| Theme | |
|---|---|
| **Classic (gold)**, the default | ![Classic](images/themes/theme-classic.png) |
| **YouTube red** | ![YouTube red](images/themes/theme-youtube-red.png) |
| **Twitch purple** | ![Twitch purple](images/themes/theme-twitch-purple.png) |
| **Ocean** | ![Ocean](images/themes/theme-ocean.png) |
| **Mint** | ![Mint](images/themes/theme-mint.png) |
| **High contrast**: brighter grey text as well, easier to read from across the room | ![High contrast](images/themes/theme-high-contrast.png) |

All six side by side: [themes.png](images/themes.png). The pictures are drawn with the board's own fonts and screen layouts, so they match what you'll see.

## Settings backup

Settings → **Backup & restore** → *Download settings* saves everything to a `.json` file. The second link includes passwords, API keys and sign-ins; keep that file private. To restore, choose the file and press *Restore & restart*, for example after a full re-flash or on a second board. Subscriber history and records stay on the board and aren't in the file.

## API quota

| What | How often | Cost |
|---|---|---|
| All channel stats | every 2 min | 1 unit |
| Latest videos | every 10 min | channels + 1 |
| Live streams (only while someone is live) | every 2 min | 1 |
| Latest comments | every 30 min | 1 per channel |
| Top videos | every 6 h | 2 per channel |
| Your new video | every 5 min for 48 h | 1 |
| Your typical views | once a day while tracking | 2 |

With 10 channels this is about 3,000–3,500 units a day, well inside the free 10,000.

## Diagnostics

If the board seems to freeze, open **`http://subcounter.local/debug`** (or `http://<board-ip>/debug`). It's a plain-text page showing why the board last started, when memory was at its lowest and what the board was doing at the time, how often the dashboard page was sent in full versus reused from your browser's saved copy, (power on, update, crash, or an automatic memory tidy-up), how long it has been running, free memory, Wi-Fi signal, what the network side is doing right now, the last 16 times the screen was busy for more than 0.4 seconds (with what it was doing each time: which web page, or "alert shown" when it was just showing a new-subscriber alert, which isn't a freeze), and the last 12 failed internet requests with the error code and how much memory was free. Copy it into a GitHub issue if you're reporting a problem.

If the board's memory gets too broken up to make secure connections (YouTube keeps failing with error -1 and the *biggest free block* is under 40 KB), it restarts itself to clear it: only after it's been up 30 minutes and when nobody has touched it for a minute. It shows "Tidying up memory" for a moment and is back in about 15 seconds; history, settings, the daily summary and recent uploads are all kept.
