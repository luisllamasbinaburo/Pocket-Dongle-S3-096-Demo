#!/usr/bin/env sh
# Copyright (c) 2026 Luis Llamas. SPDX-License-Identifier: AGPL-3.0-only
set -eu
script_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
output_dir=${1:-"$script_dir/../../docs/images"}
cmake -S "$script_dir" -B "$script_dir/build"
cmake --build "$script_dir/build" --config Release
simulator="$script_dir/build/dongle_demo_sim"
if [ -f "$script_dir/build/Release/dongle_demo_sim.exe" ]; then
    simulator="$script_dir/build/Release/dongle_demo_sim.exe"
fi
"$simulator" "$output_dir"
for name in cyan green orange magenta; do
    magick "$output_dir/$name.ppm" -strip "$output_dir/$name.png"
    rm "$output_dir/$name.ppm"
done
