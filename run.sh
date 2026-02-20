#!/bin/bash
# Wrapper script to run the main application

# Determine the script's directory
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

# Run existing script in scripts folder
"$SCRIPT_DIR/scripts/ejecutar.sh"
