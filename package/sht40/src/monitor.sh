#!/bin/sh
# SHT40 Continuous Temperature and Humidity Monitor
# Reads sensor every second and displays readings

INTERVAL=${1:-1}  # Default 1 second, can be overridden

echo "SHT40 Continuous Monitor"
echo "Press Ctrl+C to stop"
echo "------------------------"

while true; do
    DATE=$(date "+%Y-%m-%d %H:%M:%S")
    READING=$(/usr/bin/sht40 2>&1)
    if [ $? -eq 0 ]; then
        echo "[$DATE] $READING"
    else
        echo "[$DATE] ERROR: $READING"
    fi
    sleep "$INTERVAL"
done
