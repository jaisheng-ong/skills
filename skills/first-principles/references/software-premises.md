# Hidden premises in software and architecture

These aren't rules. They're places to look first during the premise audit, because these are the premises that most often go unexamined.

## Cause assumed, not measured
- "It's slow → add a cache / more servers / a faster language", before anyone has measured where the time goes. Frequent real causes: N+1 queries, missing indexes, chatty or sequential API calls, oversized payloads, blocking I/O, lock contention.
- "It crashes → add more memory / retries", when the design (loading everything into memory, unbounded queues) is the issue.
- A symptom fixed in the wrong layer: a frontend debounce for duplicate writes the backend should make idempotent; a retry loop around a race condition.

## Scale and structure assumed
- Microservices, Kubernetes, event buses, sharding or CQRS chosen for load or team size that doesn't exist. The pain behind such requests is often release process, test automation, or tangled module boundaries, which a modular monolith or better CI may solve more cheaply.
- "We need to be ready for 10× growth", with no evidence of the growth or of what would actually break first.

## The solution named in the question
- "Which framework/library/database?", when the question is whether you need one at all, or whether an existing component already does it.
- "Rewrite it in X", when the pain is concentrated in a few modules, or comes from missing tests and knowledge rather than from the language.
- Build vs. buy framed only one way.

## Requirements inherited, not chosen
- Features, limits, data formats or SLAs kept only because the old system had them.
- Conventions or "best practices" adopted from very different contexts (big-tech scale, other domains).
- Tool limitations mistaken for real constraints, or the reverse.

## Facts worth grounding in
- Measurements: profiles, latency breakdowns, query plans, error logs, actual traffic and data volume.
- Data shape, read/write ratio, consistency and durability needs.
- Failure modes: what actually happens when this component is down or slow.
- Team size and skills, operational burden, who maintains it at 3 a.m.
- Reversibility: how expensive is this decision to undo in a year?
- The code itself: if the repo is available, read it rather than guess.
