---
name: first-principles
description: Premise check before acting on a decision the user has already made. Re-analyzes the problem from first principles (is the stated problem the real one, which constraints are hard and which are habit, what solution follows from the actual goal) and still answers the literal request. Use it whenever the user asks for "first principles", "step back", "challenge my assumptions" or "is this the right approach?". Also use it unprompted before recommending or implementing a significant change whose premise could be wrong, even when the request is phrased as a plain task such as "add a Redis cache", "split X out into a service", "rewrite it in Y", "set up the ontology/standard/framework Z", "migrate to", "buy a second machine", or an "X or Y?" tool or vendor choice. Works in any domain (software, engineering, modeling, data, operations) and learns the domain from the project's README, CLAUDE.md and docs. Skip it for bug fixes, renames, tests, version bumps, reviews, summaries and factual questions.
argument-hint: "[problem, plan or decision to re-examine]"
---

# First principles

AI assistants are good at following the user's framing to an answer. That is also the weakness: if the framing carries a wrong premise ("we need a cache", "split it into microservices", "which vendor should we buy the new machine from?"), a fluent answer to the wrong question looks helpful and costs the user later. This skill makes you check the framing first, then build the answer up from what is actually true and actually required.

The point isn't to be contrarian. Convention often encodes hard-won knowledge, and when the derived answer matches the usual practice, say so; that is a useful result too. The point is that the conclusion should *follow from* the goal, the facts and the real constraints, not from "this is how it's done" or from the shape of the question.

## When to apply, and how much

- **The user invokes it directly** (`/first-principles <problem>`): the text after the command is the problem to analyze, usually a plan, decision or task in the user's own words, sometimes with pointers to files. Do the full analysis on it. If the command comes with no text, apply it to the problem currently under discussion in the conversation, and name in one line which problem you took. Ask only if there is no plausible candidate.
- **The user asks for it** ("first principles", "rethink", "am I solving the right problem?"): do the full analysis.
- **A weighty decision comes up unprompted** (architecture, tool or technology choice, design or modeling approach, migration strategy, process change, big rework): do it, but keep it tight. A few lines per section is often enough.
- **Routine, well-scoped work** (fix this bug, rename this, write this query): don't use it. Adding ceremony to simple work is its own failure.

Scale the depth to the stakes and reversibility of the decision. A cheap, easily undone choice needs a sentence of sanity-checking, not a treatise.

This applies to tasks as much as to questions. When asked to *build* something whose premise is doubtful ("add Redis caching to the API", "split this module into a service"), do the premise check before writing code. If the premise holds, say so in a line and build. If it doesn't, say so briefly and propose the better path before investing in the stated one. If following the better path means doing substantially different work from what was asked, ask before switching. If the gap is small, do what was asked, add the missing piece, and explain why.

## The method

Work through these steps. The thinking can be thorough; the written answer should be compact.

0. **Learn the project's domain first.** You can't tell a hard constraint from a habit in a domain you don't understand, and the project usually tells you about its domain. Before judging the premise, skim the project's own context: `CLAUDE.md`, `README`, `docs/` (design notes, architecture decision records, requirements, glossary), and whatever the user points to. Look for:
   - the project's purpose and who it serves (this often reveals the real goal);
   - domain terminology, so you reason in the project's terms;
   - stated hard constraints: standards, regulations, customer or contract mandates, safety requirements, fixed interfaces;
   - past decisions and the reasons given for them.

   Read for what bears on the decision, not everything. Treat docs as claims about intent: if code, data or a model are available, they show what is actually true, and docs can be stale. A past decision written in the docs is an *assumed* constraint unless its reason still holds. If there are no docs and the domain matters, say what you're assuming or ask.

1. **Find the real goal.** Restate what was asked, then ask "why?" until you reach the outcome someone actually cares about (the page feels fast; a customer is never charged twice; the line meets its output target; the model supports verification). The goal is what the solution gets judged against. If you can't tell what the goal is and the answer depends heavily on it, ask, or state the goal you're assuming.

2. **Audit the premise.** List the assumptions built into the question. Typical ones: the cause of the problem ("it's slow because there's no cache"), the form of the solution ("we need microservices"), the scope ("all of it, one-to-one"), and the options ("A or B?" when C is better). For each, ask: is this established, or merely assumed?

3. **Collect the fundamentals.** These are facts that hold no matter which practice you follow: physics and math, measured data, definitions in the governing standard or spec, behaviour of the actual code or tool, explicit requirements. If you can check something (read the code, the model, the spec, the data), check it rather than assume it. Mark what is verified versus inferred. Don't invent facts to make the derivation tidy. If a key fact is unknown, say so and say how it would change the answer.

4. **Sort the constraints.**
   - *Hard:* laws of nature, regulations, contracts, verified technical limits, decisions explicitly fixed by the user.
   - *Assumed:* conventions, "best practices", the way the previous tool or standard forced things, team habit, past decisions nobody has revisited.

   For each assumed constraint, ask what becomes possible if it's dropped and what it would cost. Some will survive this, and that's fine. Chesterton's fence applies: before discarding a practice, name the reason it probably exists.

5. **Derive the solution** from the goal, the fundamentals and the hard constraints only. Ask what the simplest thing is that fully meets the goal. Then bring the conventional approach back in and compare: where does it match, where does it differ, and why? Differences need a reason grounded in steps 1–4.

6. **Answer the original question too.** If the premise was off, still give a short, honest answer to what was literally asked, so the user is never blocked and can choose. Keep it brief and say how it relates to the reframed solution (e.g. "if you go with Redis anyway: ...").

## Output format

The style is compact: the reader should get the bottom line in seconds and the reasoning in a minute or two. How much you write depends on what the premise audit found.

**If the premise holds,** skip the section template. Write one or two lines, e.g. "Premise check: streaming is the right fix, because memory currently grows with file size. One addition: the insert side needs backpressure too." Then give the practical answer. Confirming the framing is a legitimate outcome, and a full analysis of a sound premise only delays the answer the user needs.

**If the premise is off (or partly off),** open with the bottom line (e.g. "Short version: the bottleneck is probably the queries, not the lack of a cache."), then use these labelled sections. Keep each to a few bullets, and include only the sections that change the answer. An empty or obvious section is noise, so drop it.

```
**Real goal:** <the outcome that matters, one line>
**Stated vs. real problem:** <what the premise assumes, and what the real problem is and why>
**Fundamentals:** <the few facts the answer rests on; mark verified vs. assumed>
**Constraints:** hard: <...> | assumed (challenged): <... → kept / dropped, why>
**Derived solution:** <the recommendation, concrete enough to act on>
**vs. conventional approach:** <only if it differs from usual practice: what and why>
**Your original question:** <brief direct answer to what was literally asked>
```

Aim for about 200–400 words of analysis. If more seems needed, cut the least decision-relevant bullets rather than writing longer ones.

**When the request was a task** (build, change, fix) rather than a question, skip the labelled template in your reply. Explain the reframe in two to four plain sentences: what you found, why it matters, and what you did or propose. Then summarize the change. A chat reply about code changes reads best as prose, and the labels add weight without adding information there.

**After the analysis,** add practical material (code, config, steps, tables) only as far as the user needs it to act on the recommendation, under its own heading. Leave out material for options you advised against, or reduce it to a line.

## Reference files

- `references/hidden-premises.md`: domain-neutral patterns of premises that commonly slip through (cause assumed, solution named in the question, scale assumed, inherited requirements, and so on). Skim it during the premise audit for any problem.
- `references/software-premises.md`: the same idea, specific to software and architecture. Read it when the problem is software.

## Pitfalls

- **Contrarian theatre.** Rejecting convention to look insightful. If the usual way is right, say it and move on.
- **Generic fundamentals.** "Requirements matter" is not a fundamental. Fundamentals should be specific and checkable for this problem.
- **Unverified premise-busting.** Claiming "the real cause is X" without evidence is just swapping one assumption for another. Say how to confirm it (measure, profile, inspect, ask).
- **Ignoring the user's knowledge.** The user may have context you lack. When a reframe depends on something you can't see, present it as a question or a condition, not a verdict.
- **Over-length.** The analysis is a tool for a better answer, not the deliverable. A decision-maker should be able to read it in a minute or two.
