# Grey Box Starter Kit (Flashloop edition)

Plan your AI video as a rough 3D rehearsal first. Then let Flashloop turn it into the real film.

A **grey box** is a rough video made of simple blocks. It has no detail, but it locks the three things AI video models get wrong most: **where the camera is, when the cuts happen, and how big things are.** You hand that rough video to a video model together with a few pictures of the look you want, and it films the real thing on top of your plan.

This kit lets a coding AI (Codex, Claude Code, Cursor) build that rough video for you in C++, on your own computer, for free. No video credits are spent until you are happy with the plan.

## Get it

Copy this link, paste it into your coding AI (ChatGPT Codex or Claude Code) and say "download this kit and open it":

```text
https://github.com/hussainn-bot/greybox-starter-kit
```

Or download the [ZIP](https://github.com/hussainn-bot/greybox-starter-kit/archive/refs/heads/main.zip) and open the folder in your coding AI.

## What you need

| Thing | Why |
| --- | --- |
| A coding AI that can edit files and run commands | It writes the rough 3D scene. We used GPT 6.3 Astra in Codex. |
| This kit | The small C++ renderer plus the prompts. |
| [Flashloop](https://www.flashloop.ai) connected to your AI | Makes the reference pictures and the final video. [Connect it here](https://www.flashloop.ai/mcp). The address is `https://mcp.flashloop.ai/mcp`. |

Windows also needs Visual Studio Build Tools (C++), Python and FFmpeg. Mac needs Apple's command line tools, Python and FFmpeg. Your AI can check all of this for you: see [setup](docs/SETUP.md).

## Try it in two minutes

Open this folder in your coding AI and paste:

```text
Check my tools with doctor.py (Windows) or mac_guide.py --check (Mac).
Then render the "alpine" sample and open the MP4.
Ask me before installing anything.
```

You get a five-second rough video of a plane flying past mountains. If that plays, everything works.

## Make your own film: the five steps

The full guide with every prompt is in [WORKFLOW.md](WORKFLOW.md).

1. **Shot list.** Tell your AI the idea. It writes a table: every shot, how long, what the camera does. Change it until you like it. Text is free to change.
2. **Grey box.** Paste [PROMPT.txt](PROMPT.txt) with your shot list. The AI builds the rough 3D video. Watch it, fix it, repeat.
3. **Reference pictures.** Ask Flashloop for a few stills: the character, the creature or object, the place.
4. **The video prompt.** One prompt that tells the video model: follow the rough video for cameras and cuts, follow the pictures for the look.
5. **Cheap draft, then fix.** Make a 480p draft first. Redo only the shot that went wrong. Upscale at the end.

## Commands

Windows uses `py -3 guide.py` (or `python guide.py`). Mac uses `python3 mac_guide.py`.

```sh
py -3 guide.py --list              # the films in this folder
py -3 guide.py --new my-film       # start a new film from the sample
py -3 guide.py my-film --info      # its shots and their lengths
py -3 guide.py my-film --shot 4    # render one shot only
py -3 guide.py my-film             # render the whole film
```

The video lands in `renders/my-film/my-film-guide.mp4`. More in [docs/DIRECTING.md](docs/DIRECTING.md).

## Credit

The C++ renderer and launchers in `engine/`, `guide.py`, `mac_guide.py`, `doctor.py` and `tests/` come from [C++ Motion Guide by Chase AI](https://github.com/cth9191/cpp-motion-guide), used under the [MIT license](LICENSE). The Flashloop workflow, prompts and example film in this kit are ours.

## Example film: COLOSSUS

`films/colossus` is the 25-second, 11-shot rough video from the Flashloop Twins tutorial (a knight on a cliff, a mountain that stands up). Render it with `py -3 guide.py colossus` and read `film.cpp` to see how cameras and shots are set.
