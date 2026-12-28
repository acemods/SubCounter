# Claude and Codex (ChatGPT) usage on SubCounter

SubCounter can show how much of your **Claude** plan's and your **ChatGPT** plan's (Codex) **5-hour** and **weekly** limits you've used, with when each one resets. You can set up either or both. The numbers come from your accounts, so they're the same whichever computer you use them on.

<img src="images/claude-card.png" width="420" alt="AI usage card on the dashboard, with Claude and Codex">

For Codex you need v15.0 or later (Claude: v14.8), and the board already connected to Home Assistant (see [Home Assistant](HOME-ASSISTANT.md)).

## How it works

```
Claude account   ──>  Home Assistant (Claude Usage integration, every 5 min)  ──┐
ChatGPT account  ──>  Home Assistant (Codex-LB Rates integration)            ──┴──>  SubCounter (reads the sensors every minute)
```

Home Assistant asks Anthropic and OpenAI for your usage. The board only reads the resulting sensors from Home Assistant with its existing Home Assistant token. **Your Claude and ChatGPT sign-ins are never stored on the board.**

Both integrations are community projects, not Anthropic or OpenAI products. They read the same usage figures the services' own usage pages show. If Anthropic or OpenAI changes how that works, an integration may stop working until it's updated.

## 1. Install HACS (if you don't already have it)

HACS is the Home Assistant Community Store. It's how you install community integrations. You need a free GitHub account.

**Home Assistant Container (Docker, for example on a Synology NAS):**

1. Open a terminal on the NAS (SSH), or the Home Assistant container's terminal in Container Manager / Portainer.
2. Go inside the container: `docker exec -it homeassistant bash` (use your container's name if it's different; `docker ps` lists them).
3. Run the HACS download script: `wget -O - https://get.hacs.xyz | bash -`
4. Type `exit`, then restart the container: `docker restart homeassistant`.

**Home Assistant OS / Supervised:** Settings → Add-ons → Add-on Store → ⋮ → Repositories, add `https://github.com/hacs/addons`, install and start **Get HACS**, and follow its log.

Then, for either:

5. Clear your browser cache (or hard-refresh) and open Home Assistant.
6. Settings → Devices & Services → **Add Integration** → search **HACS**. Tick the acknowledgements and submit.
7. HACS shows a code. Open the GitHub link it gives, sign in, and enter the code. HACS appears in the sidebar.

## 2. Install the Claude Usage integration

1. Open **HACS** in the sidebar, search for **Claude Usage** and open it.
2. Press **Download**, then restart Home Assistant (Settings → ⋮ top right → Restart).
3. Settings → Devices & Services → **Add Integration** → search **Claude Usage**.
4. It shows an authorisation link. Open it, sign in to your Claude account and approve.
5. You're shown an authorisation code. Copy it, paste it into Home Assistant and press Submit.

Home Assistant now has sensors such as **Session Usage**, **Session Reset Time**, **Week Usage** and **Weekly Reset Time**.

**Leave the update interval at the default 300 seconds.** The integration's author reports that asking Anthropic too often gets the usage figures blocked for around 24 hours, including on claude.ai and in Claude Code. The board reading Home Assistant every minute is fine: that doesn't reach Anthropic.

If the board uses a separate non-admin Home Assistant user (recommended), it can still read these sensors. Nothing extra is needed.

## 2b. Codex (ChatGPT) usage: install Codex-LB Rates

The limits that ChatGPT plans show as percentages are the **Codex** limits (OpenAI's coding agent): a 5-hour window and a weekly one. OpenAI sometimes changes or pauses the 5-hour window, so the board copes with only one.

Codex-LB Rates isn't in HACS's built-in list. Add it as a custom repository:

1. **HACS** → **⋮** (top right) → **Custom repositories**.
2. Repository: `https://github.com/uniskela/codex-lb-rates`, Type: **Integration** → **Add**.
3. Search HACS for **Codex-LB Rates** → **Download**, then restart Home Assistant.
4. Settings → Devices & Services → **Add Integration** → **Codex-LB Rates** → choose **ChatGPT / Codex CLI**.
5. Sign in with the recommended **device code**: you're given a code to enter on OpenAI's site.

Its sensors are on a device named after your account, for example *5h remaining*, *5h resets*, *Weekly remaining* and *Weekly resets* (v15.1 or later finds them). It reports **% left**. The board turns that into % used, so it matches Claude (*The Codex sensors show % left* in settings, ticked automatically). Its reset sensors are countdowns ("6d 5h"): the board uses the exact time they keep in their `resets_at` attribute, or reads the countdown itself.

**If OpenAI pauses the 5-hour limit**, the *5h remaining* sensor disappears from Home Assistant and only *Weekly remaining* is left. Leave *5-hour usage* set to None on the board: Codex then shows just its weekly bar. If the limit comes back, press **Find sensors** again.

## 3. Pick the sensors on the board

1. Open the board's **Settings** page → **Home Assistant**.
2. Press **Find sensors**. Under **Claude usage** and **Codex usage (ChatGPT)**, the board picks each one's 5-hour %, weekly %, and both reset-time sensors. Check them (the dropdowns show each sensor's current value).
3. Choose whether to show AI usage on the idle clock, and whether to pop up on the board at 80% and 95%.
4. Press **Save**. The board restarts.

The reset-time sensors are optional. Without them you get the percentages but no countdowns.

## Where it appears

- **On the board:** long-press the screen → swipe to the second menu page → **AI usage**. With one service: two gauges, 5-hour and this week. With both: a block each with bars. Either way with reset countdowns. Green below 80%, amber from 80%, red from 95%. Shake or press BOOT to refresh.
- **Pop-ups:** when a limit passes 80% and again at 95% (not on the first reading after start-up).
- **Phone notifications:** tick *Claude usage passes 80% / 95%* under Notifications in settings (needs ntfy set up). It covers Codex too.
- **Idle clock:** "Claude 42% - week 18%" and "Codex week 1%" take their turns on the bottom line.
- **Dashboard:** an **AI usage** card (with Claude / Codex buttons for the graph when you have both) with bars, reset times and a graph over 24 hours, 7 days or 30 days. The board saves a reading every 10 minutes and keeps 31 days.

## If it doesn't work

| What you see | What to do |
|---|---|
| *No Claude or Codex usage sensors found* after Find sensors | Check the integration is set up and its sensors show values in Home Assistant (Settings → Devices & Services). The board finds sensors with "claude", "codex" or "chatgpt" in their name, and Codex-LB Rates' "5h / Weekly remaining" and "… resets" sensors (v15.1 or later). If one is missed, reload the settings page without pressing Find sensors and type its Entity ID into the box. |
| Codex has no 5-hour bar, and no *5h remaining* sensor in Home Assistant | OpenAI has paused the 5-hour limit. Leave *5-hour usage* set to None; press **Find sensors** again if the sensor comes back. |
| Codex shows the opposite of what you expect (e.g. 90% when you've barely used it) | Untick or tick *The Codex sensors show % left* in settings to match the sensors you picked. |
| Gauges show **--** | The sensor is *unavailable* in Home Assistant. Open it there: the integration may need you to sign in again, or Anthropic may be limiting requests. |
| *Sensor not found: sensor.xxx* | The sensor was renamed in Home Assistant (this happens if Anthropic renames a limit). Press **Find sensors** again and pick the new one. |
| **Old reading** | The board hasn't had an answer from Home Assistant for 15 minutes. `/debug` shows the last answer and any error. |
