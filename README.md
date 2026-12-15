# TdJsonAuto

**RU** | [EN](#english)

---

## Русский

Готовые сборки `tdjson` из [TDLib](https://github.com/tdlib/td) для Windows x64 и Linux x64. Пересобираются автоматически из upstream-ветки `tdlib/td` master.

### Что в релизах

Каждый релиз (`tdlib-v<версия>-<sha>` для master-сборок, `tdlib-v<версия>` для upstream-тегов) содержит:

| Ассет | Платформа | Тулчейн |
|---|---|---|
| `tdlib-v<ver>-windows-x64.zip` | Windows x64 | MinGW-w64 UCRT64 (MSYS2), gcc, CMake + Ninja |
| `tdlib-v<ver>-linux-x64.tar.gz` | Linux x64 | gcc, CMake + Ninja (Ubuntu 24.04) |
| `SHA256SUMS` | — | проверка: `sha256sum -c SHA256SUMS` |

```
tdlib-v<ver>-windows-x64/
  include/td/telegram/td_json_client.h
  include/td/telegram/tdjson_export.h
  lib/libtdjson.dll.a       # импорт-либа для gcc/cgo
  bin/libtdjson.dll
  bin/libstdc++-6.dll, libgcc_s_seh-1.dll, libwinpthread-1.dll
  BUILD_INFO.txt            # точные версии тулчейна
  LICENSE_1_0.txt

tdlib-v<ver>-linux-x64/
  include/td/telegram/td_json_client.h
  include/td/telegram/tdjson_export.h
  lib/libtdjson.so          # линковать с -ltdjson
  lib/libtdjson.so.<ver>    # runtime, SONAME
  BUILD_INFO.txt
  LICENSE_1_0.txt
```

Параметры сборки: `-DCMAKE_BUILD_TYPE=Release`, LTO off, статические библиотеки off, собирается только target `tdjson`, бинарники обрезаны `strip`. На Windows OpenSSL и zlib слинкованы статически (кроме MinGW-рантайма никаких DLL не нужно); на Linux — системные `libssl.so.3`, `libcrypto.so.3`, `libz.so.1`.

### Политика релизов

Ежедневный cron проверяет upstream master и запускает сборку, только если появились новые коммиты **и** выполнено хотя бы одно условие:

- с прошлого master-релиза набралось **10 новых коммитов**;
- прошлому релизу **3 дня** или больше.

Нет новых коммитов — ничего не собирается. Upstream-теги версий (`v1.8.x`) собираются один раз, при первом появлении.

Ручной запуск (`workflow_dispatch`):

| Вход | По умолчанию | Смысл |
|---|---|---|
| `ref` | `master` | Ref TDLib: `master` или тег/версия вроде `1.8.72` |
| `force` | `true` | Пересобрать и перезалить, даже если релиз уже есть |
| `min_commits` | `10` | Порог новых коммитов для master |
| `max_age_days` | `3` | Максимальный возраст прошлого релиза до пересборки |

### Использование

Windows (MinGW / cgo):

```bash
gcc app.c -Iinclude -Llib -ltdjson -o app.exe
# положить bin/*.dll рядом с app.exe
```

Linux:

```bash
gcc app.c -Iinclude -Llib -ltdjson -Wl,-rpath,'$ORIGIN/lib' -o app
# или export LD_LIBRARY_PATH=/path/to/lib
```

### Совместимость

- Linux-бинарники собраны на **Ubuntu 24.04** (glibc 2.39, gcc 13) и работают на Ubuntu 24.04/26.04, Debian 13, RHEL 10+ и других дистрибутивах с glibc >= 2.39. Для старых систем (Ubuntu 22.04, Debian 12, RHEL 9) поменяйте `runs-on` у джобы `linux` на `ubuntu-22.04` (glibc 2.35).
- Windows-бинарники собраны MSYS2 UCRT64 gcc (базовый x86-64, рантайм UCRT), рантайм-DLL MinGW приложены.
- `BUILD_INFO.txt` в каждом архиве хранит точные версии компилятора/CMake/библиотек.

### Как ускорена сборка

- **ccache** + кэш GitHub Actions, ключ по коммиту, восстановление из свежего кэша той же платформы (`actions/cache/restore` + `actions/cache/save`, кэш сохраняется даже при упавшей сборке). `CCACHE_COMPILERCHECK=content` и `CCACHE_NOHASHDIR=1` сохраняют попадания на свежих раннерах; `CCACHE_MAXSIZE=2G`.
- **Кэш пакетов MSYS2** через `msys2/setup-msys2` (`cache: true`, `update: false`).
- Собирается только target `tdjson` (без тестов и статических либ), LTO off.
- Windows и Linux собираются параллельно; релиз публикуется, только если оба билда успешны.
- Сам репо не чекаутится — только depth-1 fetch upstream-коммита.

### Лицензия

Бинарники — сборки [TDLib](https://github.com/tdlib/td) под Boost Software License 1.0 (`LICENSE_1_0.txt` лежит в каждом архиве).

---

## English

[RU](#русский) | **EN**

Prebuilt [TDLib](https://github.com/tdlib/td) `tdjson` shared libraries for Windows x64 and Linux x64, rebuilt automatically from upstream `tdlib/td` master.

### What you get

Every release (`tdlib-v<version>-<sha>` for master builds, `tdlib-v<version>` for upstream tags) ships:

| Asset | Platform | Toolchain |
|---|---|---|
| `tdlib-v<ver>-windows-x64.zip` | Windows x64 | MinGW-w64 UCRT64 (MSYS2), gcc, CMake + Ninja |
| `tdlib-v<ver>-linux-x64.tar.gz` | Linux x64 | gcc, CMake + Ninja (Ubuntu 24.04) |
| `SHA256SUMS` | — | verify with `sha256sum -c SHA256SUMS` |

```
tdlib-v<ver>-windows-x64/
  include/td/telegram/td_json_client.h
  include/td/telegram/tdjson_export.h
  lib/libtdjson.dll.a       # import lib for gcc/cgo
  bin/libtdjson.dll
  bin/libstdc++-6.dll, libgcc_s_seh-1.dll, libwinpthread-1.dll
  BUILD_INFO.txt            # exact toolchain versions
  LICENSE_1_0.txt

tdlib-v<ver>-linux-x64/
  include/td/telegram/td_json_client.h
  include/td/telegram/tdjson_export.h
  lib/libtdjson.so          # link with -ltdjson
  lib/libtdjson.so.<ver>    # runtime, SONAME
  BUILD_INFO.txt
  LICENSE_1_0.txt
```

Build details: `-DCMAKE_BUILD_TYPE=Release`, LTO off, static libraries off, only the `tdjson` target is built, binaries are stripped. Windows links OpenSSL/zlib statically (no extra DLLs beyond the MinGW runtime); Linux links system `libssl.so.3`, `libcrypto.so.3`, `libz.so.1`.

### Release policy

A daily scheduled workflow checks upstream master and builds only when there is something new **and** one of:

- at least **10 new upstream commits** since the last master release, or
- the last release is **3 days old** or more.

No new commits — nothing is built. Upstream version tags (`v1.8.x`) are built once, when first seen.

Manual runs (`workflow_dispatch`):

| Input | Default | Meaning |
|---|---|---|
| `ref` | `master` | TDLib ref: `master` or a tag/version like `1.8.72` |
| `force` | `true` | Rebuild and re-upload even if the release already exists |
| `min_commits` | `10` | Commit threshold for master builds |
| `max_age_days` | `3` | Max age of the last release before rebuilding |

### Usage

Windows (MinGW / cgo):

```bash
gcc app.c -Iinclude -Llib -ltdjson -o app.exe
# put bin/*.dll next to app.exe
```

Linux:

```bash
gcc app.c -Iinclude -Llib -ltdjson -Wl,-rpath,'$ORIGIN/lib' -o app
# or export LD_LIBRARY_PATH=/path/to/lib
```

### Compatibility notes

- Linux binaries are built on **Ubuntu 24.04** (glibc 2.39, gcc 13), so they run on Ubuntu 24.04/26.04, Debian 13, RHEL 10+ and other distros with glibc >= 2.39. For older distros (Ubuntu 22.04, Debian 12, RHEL 9) change `runs-on` for the `linux` job to `ubuntu-22.04` (glibc 2.35).
- Windows binaries are built with the MSYS2 UCRT64 gcc (x86-64 baseline, UCRT runtime) and bundle the MinGW runtime DLLs.
- `BUILD_INFO.txt` in each archive records the exact compiler/CMake/library versions used.

### How the build is sped up

- **ccache** with GitHub Actions cache, keyed by commit and restored from the newest cache of the same platform (`actions/cache/restore` + `actions/cache/save`, saved even when the build fails). `CCACHE_COMPILERCHECK=content` and `CCACHE_NOHASHDIR=1` keep hits valid across fresh runner images; `CCACHE_MAXSIZE=2G`.
- **MSYS2 package cache** via `msys2/setup-msys2` (`cache: true`, `update: false`).
- Only the `tdjson` target is compiled (no tests, no static libs), LTO off.
- Windows and Linux build in parallel jobs; the release job only runs when both succeed.
- The repo itself is never checked out — only a depth-1 fetch of the upstream commit.

### License

Binaries are builds of [TDLib](https://github.com/tdlib/td), licensed under the Boost Software License 1.0 (`LICENSE_1_0.txt` is included in every archive).
