#!/bin/bash 
echo "*****************************************************"
echo "this is post build!! current configure is :$1"

# IOT Studio: <ProjName>.elf; VS Code/CMake: use the newest .elf
elf="$2.elf"
[ -f "$elf" ] || elf=$(ls -t *.elf 2>/dev/null | head -n 1)

tc32-elf-objcopy -v -O binary "$elf" $1.bin

# Locate the check tool next to this script
script_dir=$(cd "$(dirname "$0")" && pwd)
if [ "$(uname)" = "Linux" ]; then
    echo "Linux OS"
    echo "check_fw in Linux..."
    chmod 755 "$script_dir/check_fw"
    "$script_dir/check_fw" $1.bin
else
    echo "Windows OS"
    echo "check_fw in Windows..."
    "$script_dir/tl_check_fw2.exe" $1.bin
fi
echo "**************** end of post build ******************"
