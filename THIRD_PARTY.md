# Third-party code

libArT uses the MIT license (see [LICENSE](LICENSE)). The MIT license applies
to all files in this repository, except the files in the first list below.
Each part in the lists below keeps its own copyright and license.

## Files in this repository

| Files | Copyright holder | License | Notes |
|-------|------------------|---------|-------|
| `src/storage/fatfs/` | ChaN | FatFs license (BSD-style, see `src/storage/fatfs/LICENSE.txt`) | FatFs R0.16. `ffconf.h` holds the libArT configuration. |
| `src/utils/tfp_printf.h`, `src/utils/tfp_printf.cpp` | Kustaa Nyholm / SpareTimeLabs | BSD 3-clause (license text in `src/utils/tfp_printf.h`) | Changed. The code is C++ and has fixes and additions, for example `%f`. |
| `src/utils/pch.h` | Melissa E. O'Neill | Apache-2.0 (notice in the file header) | From `pcg_basic.c` of [pcg-c-basic](https://github.com/imneme/pcg-c-basic). Changed to a C++ class. `next_float()` uses the method of Sebastiano Vigna. |
| `src/utils/lists.h`, `src/utils/lists.cpp` | Liviu Ionescu (µOS++) | MIT (license text in each file header) | Reformatted with clang-format. |

The FatFs license needs no notice in a binary distribution. The BSD 3-clause
license of `tfp_printf` needs the copyright notice and the license text in
the documentation of a binary distribution. The target `art-core` always
contains `tfp_printf`. Thus a firmware that links `art-core` must include
that notice.

The Apache-2.0 license of `pch.h` needs a copy of the license, and of the
notices in `pch.h`, with a binary distribution. The target `art-core` also
always contains `pch.h`. Thus a firmware that links `art-core` must include
them.

## Dependencies that CMake fetches

CMake fetches these projects at configure time. They are not part of this
repository. Each project has its own license.

| Project | License | Where |
|---------|---------|-------|
| [Ryu](https://github.com/ulfjack/ryu) (Ulf Adams) | Boost Software License 1.0 (Ryu is also available under Apache-2.0) | `cmake/ryu.cmake`. `src/utils/ryu_float.c` includes the Ryu sources. |
| [doctest](https://github.com/doctest/doctest) | MIT | `tests/CMakeLists.txt`. Tests only, not in firmware. |
| [ETL](https://github.com/ETLCPP/etl) | MIT | `CMakeLists.txt` |
| [ArduinoJson](https://github.com/bblanchon/ArduinoJson) | MIT | `CMakeLists.txt` |
| [littlefs](https://github.com/littlefs-project/littlefs) | BSD 3-clause | Target `art-storage-littlefs` (optional) |
| [span-compat](https://github.com/armint/span-compat) | Same author as libArT | `cmake/span-compat.cmake` |
