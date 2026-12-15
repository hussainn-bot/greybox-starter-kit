# From an idea to a finished AI film

Five steps. The rule behind all of them: **fix things at the cheapest step.** Changing a line in a table is free. Re-rendering a rough video takes seconds. Regenerating a finished AI video costs credits and minutes. So get each step right before you move on.

Everything below is a prompt you paste into your coding AI (Codex, Claude Code, Cursor) with [Flashloop connected](https://www.flashloop.ai/mcp).

## 1. Shot list

Say your idea out loud or type it, messy is fine. Add films, pictures or videos whose look you like.

```text
Turn my idea into a shot list. Give me the table first and wait. Do not write code yet.

Idea: [one or two sentences]
Place, time of day, weather: [setting]
Who and what is in it, with real sizes: [a man 1.8 m, a tower 40 m ...]
Length: [seconds] at 24 frames a second. Shots: [how many]

For every shot give: start time, end time, number of frames, where the camera is,
the lens in mm, how the camera moves, what happens, and what the viewer learns.
Cuts land on whole frames. The total must be exact.
Put the camera where a real crew could stand.
Put something familiar next to anything huge so its size reads.
Tell me what a rough block video cannot show (smoke, snow, fog), so the final prompt covers it.
```

A 25-second film at 24 frames a second is **600 frames**. If you have a reveal, give it room: time to see nothing, then time to see it.

## 2. Grey box

Open this folder in your coding AI. Paste [PROMPT.txt](PROMPT.txt) and your shot list under it.

When the rough video comes back:

- Watch it at normal speed with no sound. Can you follow the story?
- Look at the start and end of the important shots, and at each cut.
- Change one thing at a time ("shot 6: start the camera lower", "make the arm lift later").
- Re-render one shot with `--shot 6` instead of the whole film while you tune it.

Stop when the rough video tells the story on its own.

## 3. Reference pictures

The rough video decides *where* and *when*. These pictures decide *what it looks like*. Ask Flashloop for them through your AI.

Each picture answers one question:

- **Character sheet**: who is this, front, side and back.
- **Creature or object sheet**: the big thing, with its materials.
- **Empty location**: the place with nobody in it.
- **Insert** (only if the story needs it): one close detail.

```text
Use Flashloop to make this reference picture.
A wide photograph of [place], seen from [height and lens].
[One object] sits in [part of the frame]. Leave [area] empty.
Light comes from [source]. [What is in shadow].
[Two surface details]. [Weather and how far you can see].
```

Do not show the rough video to the image model. A grey ball should become a living eye, not a nicer grey ball.

## 4. The video prompt

Use a video model that takes a **reference video plus reference pictures**. On Flashloop that is **Happy Wan** (up to 10 videos and 50 pictures, clips up to 45 seconds). Seedance 2.5 also works for clips up to 30 seconds.

```text
[GOAL]
A [length] film about [who, what happens, how it ends].

[REFERENCES]
@video1 is the rehearsal. Match its cuts, framing, camera moves and distances exactly.
Its blocks only mark position and size. Invent natural, real movement.
@image1 is [character and materials].
@image2 is [the other subject].
@image3 is [place, weather, light].

[CONTINUITY]
[How many of each thing, their sizes, which side of the screen, what never moves.]

[TIMED SHOTS]
[Paste the shot list times. Say what changes and what stays still in each.]

[LOOK]
[Light, colour, surfaces, how the camera behaves.]

[SOUND]
[The few sounds that matter, and when each one starts.]

[AVOID]
[Only real risks: an extra cut, a second copy of the character, the grey materials showing.]
```

Two things people forget:

- Tell it the rough video is **a plan, not a look**. The stiff block movement must not survive.
- Write the **sound**. Nothing in the rough video or the pictures carries it.

## 5. Cheap draft, then fix

Ask for the price first, then make a **480p draft**. A draft shows you the same mistakes as a full-quality render, for about a quarter of the credits.

```text
Ask Flashloop for a quote, then generate a 480p draft with Happy Wan, 16:9, with sound:
the rehearsal video as @video1, the reference pictures in order, and the prompt above.
```

If one shot is wrong, do not redo the film:

```text
Shot 6 is wrong: [what]. Make only that shot again as a short clip, using the frame before it
and the frame after it as start and end. Then cut it into the draft with FFmpeg.
```

If the *timing* is wrong, go back to step 2, change that one shot in the grey box, and use the new short render as the reference.

When the cut is right, **upscale** it. Upscaling keeps the exact frames you approved. A brand new high-quality generation can change the performance, so you would have to check it all again.
