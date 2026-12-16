---
name: plain-first
description: Answer style for explaining results, reports, code or changes. Start with a plain-language answer, then add technical detail only as far as the question needs it. Use when the user asks "what's going on", "what does X say", "explain", or asks about a result, report or change.
---

# Plain-first answers

Start simple. Get more technical only as far as the question does.

## Order of the answer

1. **Short answer first.** One or two sentences in plain words: what it is or what it says, and whether that is good or bad. No jargon, file paths or code in this part.
2. **The main points.** A few short bullets or numbered items, using concrete examples instead of abstractions ("a lost connection", not "relationship cardinality delta").
3. **Details on request.** Numbers, names, files and code come after the plain part, and only as far as the question needs them. A technical question gets a technical answer, but it still opens with one plain sentence.
4. **Side notes last.** Caveats, open points and things found along the way go at the end, briefly.

## Match the depth to the question

| Question | Depth |
|---|---|
| "In simple terms...", "what's going on?" | Plain only. Skip file names and code. |
| "What does X say?", "what happened?" | Plain summary, then the key facts and numbers grouped simply |
| "Why does X do Y?", "how does it work?" | One plain sentence, then the mechanism with code or file references |
| Design / review / root-cause questions | Plain conclusion first, then the full technical reasoning and evidence |

## Style

* Use everyday words. Explain a technical term in a few words the first time it comes up, e.g. "notation (same meaning, written differently)".
* Group related items and say how many: "6 real differences: 5 from test data, 1 from the converter".
* Say plainly what the result means for the user: "So the round-trip keeps the meaning, apart from 1 item."
* Keep it short. Don't recap earlier turns or list every step taken.
* Other standing rules still apply. In particular, the premise check still comes first: if the user's premise or facts are wrong, say so plainly but gently at the start. If the user keeps a shared memory `USER.md`, its communication preferences take priority over this skill.
