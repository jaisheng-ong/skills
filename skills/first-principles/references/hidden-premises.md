# Hidden premises: domain-neutral patterns

These are the premises that most often slip through unexamined, in any domain. Use them as prompts during the premise audit. For each one, the project's docs (README, CLAUDE.md, docs/) and data usually tell you whether it holds.

## The cause is assumed, not established
The question names a cause nobody has measured. "Output dropped because the machine is old." "Costs rose because of supplier prices." "The page is slow because there's no cache."
*Check:* what evidence exists? What would you measure to confirm it? What else would produce the same symptom?

## The solution is named in the question
"Which X should we buy/build/adopt?" skips "do we need X at all?". It also hides option C when the question offers A or B.
*Check:* restate the need without naming any solution. What is the simplest thing that meets it? Does something existing already do it?

## The symptom is treated in the wrong place
The fix targets where the problem shows up, not where it originates. A downstream inspection for an upstream process defect; a frontend guard for a backend guarantee; more staff for a broken handover.
*Check:* trace the symptom back. Where could a single change prevent it?

## Scale, growth or completeness is assumed
"We must be ready for 10×." "Model/document/automate everything." "It has to cover all cases."
*Check:* what scale or coverage do the actual goal and data require today? What breaks first, and when?

## Requirements are inherited, not chosen
Features, limits, formats, layouts or procedures kept because the old system, tool, standard version or supplier had them.
*Check:* for each, who needs it now and why? Is it a real requirement or a workaround for a past limitation?

## Convention is imported from a different context
"Best practice" from a much larger organisation, another industry, or another era.
*Check:* do the conditions that made it best practice apply here?

## A tool or vendor limitation is taken as a law (or the reverse)
"We can't do X" because the current tool can't. Or "the standard allows it" when the mandated tool doesn't support it.
*Check:* separate what the domain or standard requires from what the tool happens to do.

## The goal is a proxy
The stated goal stands in for the real one: "diagrams look the same" for "nothing gets lost"; "100% test coverage" for "few production bugs"; "more features" for "customers renew".
*Check:* ask why until you reach the outcome that actually matters, then judge solutions against that.

## Who maintains it is ignored
The solution works on day one but needs skills, time or ownership nobody has.
*Check:* who runs, maintains and pays for this in a year?
