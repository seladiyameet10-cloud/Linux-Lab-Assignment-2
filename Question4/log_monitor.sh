#!/bin/bash
tail -f app.log 2>/dev/null | grep --line-buffered "ERROR" | tee -a error_report.txt
