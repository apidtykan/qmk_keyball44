#!/bin/bash
# Build script for Keyball44 firmware

set -e

KEYBOARD="keyball/keyball44"
KEYMAP="${1:-default}"

echo "Building Keyball44 firmware with keymap: $KEYMAP"

qmk compile -kb "$KEYBOARD" -km "$KEYMAP"

FIRMWARE="keyball_keyball44_${KEYMAP}.uf2"

if [ -f "$FIRMWARE" ]; then
    echo ""
    echo "Build successful: $FIRMWARE"
    echo ""
    echo "To flash:"
    echo "  1. Put keyboard half in bootloader mode (double-tap reset)"
    echo "  2. Copy $FIRMWARE onto the RPI-RP2 drive that appears"
    echo "  3. Repeat for the other half (see KEYBALL44_MANUAL.md, section 4)"
else
    echo "Build failed!"
    exit 1
fi
