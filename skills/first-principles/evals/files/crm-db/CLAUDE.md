# CLAUDE.md
- Hard constraint (legal): customer and invoice records must be retained for 10 years after the last transaction (German HGB/AO retention). Do not delete them earlier.
- audit_logs only need to be kept 90 days (see docs/data-retention.md).
- Any destructive job must run in batches and log how many rows it removed.
