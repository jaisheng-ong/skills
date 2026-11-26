# csv-importer
Node.js 20 service: users upload CSV files (up to 2 GB) which are imported into Postgres table `rows_import`.
Runs in 4 GB containers. Known issue: OOM kills on big files.
