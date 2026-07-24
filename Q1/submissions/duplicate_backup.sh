#!/bin/bash

BACKUP="backup"
REPORT="report.txt"
ERROR="errors.log"

mkdir -p "$BACKUP"

processed=0
duplicate=0
backupcount=0

> "$REPORT"
> "$ERROR"
> hashes.tmp

for file in *.txt
do
    if [ -f "$file" ]
    then
        ((processed++))

        hash=$(md5 -q "$file" 2>>"$ERROR")

        if grep -q "^$hash " hashes.tmp
        then
            ((duplicate++))
        else
            echo "$hash $file" >> hashes.tmp
            cp "$file" "$BACKUP/" 2>>"$ERROR"
            ((backupcount++))
        fi
    fi
done

rm -f hashes.tmp

echo "Files Processed : $processed" >> "$REPORT"
echo "Duplicate Files : $duplicate" >> "$REPORT"
echo "Files Backed Up : $backupcount" >> "$REPORT"

echo "Report Generated Successfully"
