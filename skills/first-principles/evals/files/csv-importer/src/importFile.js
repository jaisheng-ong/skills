const fs = require('fs/promises');
const { parse } = require('csv-parse/sync');
const { pool } = require('./db');

async function importFile(path) {
  const text = await fs.readFile(path, 'utf8');
  const records = parse(text, { columns: true, skip_empty_lines: true });
  for (const r of records) {
    await pool.query(
      'INSERT INTO rows_import (sku, qty, price) VALUES ($1, $2, $3)',
      [r.sku, Number(r.qty), Number(r.price)]
    );
  }
  return records.length;
}

module.exports = { importFile };
