#!/bin/bash
SUBMISSIONS_DIR="./submissions"
BACKUP_DIR="./backup_unique"
REPORT_FILE="./report.txt"
ERROR_LOG="./errors.log"

total_files=0; duplicate_files=0; backed_up_files=0
> "$REPORT_FILE"; > "$ERROR_LOG"
mkdir -p "$BACKUP_DIR" 2>>"$ERROR_LOG"

seen_hashes=$(mktemp)
for file in "$SUBMISSIONS_DIR"/*; do
    [ -f "$file" ] || continue
    total_files=$((total_files + 1))
    hash=$(md5sum "$file" 2>>"$ERROR_LOG" | awk '{print $1}')
    if grep -q "^$hash$" "$seen_hashes" 2>>"$ERROR_LOG"; then
        duplicate_files=$((duplicate_files + 1))
        echo "Duplicate: $file" >> "$REPORT_FILE"
    else
        echo "$hash" >> "$seen_hashes"
        cp "$file" "$BACKUP_DIR/" 2>>"$ERROR_LOG" && backed_up_files=$((backed_up_files + 1))
    fi
done
rm -f "$seen_hashes"

{
  echo "===== Report ====="
  echo "Total: $total_files | Duplicates: $duplicate_files | Backed up: $backed_up_files"
} >> "$REPORT_FILE"
cat "$REPORT_FILE"
