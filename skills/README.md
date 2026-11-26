# Personal Usage Skills

- **[skill-installer](./skill-installer/SKILL.md)**: Audit and install skills downloaded from skill markets (from a folder you choose) into global or project Cursor skills.
- **[skill-audit](./skill-audit/SKILL.md)**: Scan for vulnerabilities, severity, and security threats before any *skills* are used.
  * Industry-Standard Security Check Used: [OWASP Agentic Skills Top 10](https://owasp.org/projects/agentic-skills-top-10)

# Workflow Skills

- **[first-principles](./first-principles/SKILL.md)**: Check the premise before acting on a decision ("add a Redis cache", "migrate to X", "X or Y?"). It separates hard constraints from habit, derives the solution from the real goal and still answers the literal request. Reads the project's README, CLAUDE.md and docs to learn the domain. Invoke with `/first-principles [problem]`.
  * [references/](./first-principles/references/): catalogues of common hidden premises (general and software).
  * [evals/](./first-principles/evals/): test prompts and sample projects for benchmarking the skill.
- **[plain-first](./plain-first/SKILL.md)**: Answer style for explanations. It gives a plain-language answer first and adds technical detail only as far as the question needs.
- **[grill-me](./grill-me/SKILL.md)**: Runs a relentless interview to sharpen a plan or design. You have to invoke it manually because model invocation is disabled. It hands off to a separate `grilling` skill, which must be installed too.

> Browser skills Security Check: [SkillCheck by Repello](https://skills.repello.ai/)
