# TdJsonAuto

[![CI](https://github.com/rxzsu/tdjson-builds/actions/workflows/tdlib.yml/badge.svg)](https://github.com/rxzsu/tdjson-builds/actions/workflows/tdlib.yml)
[![Latest release](https://img.shields.io/github/v/release/rxzsu/tdjson-builds?display_name=tag)](https://github.com/rxzsu/tdjson-builds/releases/latest)
[![Downloads](https://img.shields.io/github/downloads/rxzsu/tdjson-builds/total)](https://github.com/rxzsu/tdjson-builds/releases)
[![Stars](https://img.shields.io/github/stars/rxzsu/tdjson-builds?style=social)](https://github.com/rxzsu/tdjson-builds/stargazers)

**⭐ Полезно? Поставь звезду репозиторию — это помогает другим найти сборки.**

**RU** | [EN](#english)

---

## Русский

Готовые сборки `tdjson` из [TDLib](https://github.com/tdlib/td) для **Windows x64**, **Linux x64 (glibc и musl)** и **macOS arm64**. Пересобираются автоматически из upstream-ветки `tdlib/td` master, новые upstream-теги `v1.8.x` — при первом появлении.

### Что в релизах

Каждый релиз (`tdlib-v<версия>-<sha>` для master-сборок, `tdlib-v<версия>` для upstream-тегов) содержит:

| Ассет | Платформа | Тулчейн |
|---|---|---|
| `tdlib-v<ver>-windows-x64.zip` | Windows x64 | MinGW-w64 UCRT64 (MSYS2), gcc |
| `tdlib-v<ver>-linux-x64.tar.gz` | Linux x64, glibc | gcc (Ubuntu 24.04) |
| `tdlib-v<ver>-linux-x64-musl.tar.gz` | Linux x64, musl | gcc (Alpine 3.22) |
| `tdlib-v<ver>-macos-arm64.tar.gz` | macOS arm64 (Apple Silicon) | clang (macos-26) |
| `SHA256SUMS` | — | проверка: `sha256sum -c SHA256SUMS` |

Все сборки: `Release`, LTO off, только target `tdjson`, `strip`, обязательный smoke-тест по распакованному архиву (`td_json_client_create` + `getOption "version"`).

Каждый релиз получает build provenance attestation (Sigstore) на стабильные ассеты — проверить: `gh attestation verify tdjson-linux-x64.tar.gz --repo rxzsu/tdjson-builds`.

```
tdlib-v<ver>-windows-x64/       tdlib-v<ver>-linux-x64[-musl]/   tdlib-v<ver>-macos-arm64/
  include/td/telegram/            include/td/telegram/             include/td/telegram/
  lib/libtdjson.dll.a             lib/libtdjson.so                 lib/libtdjson*.dylib*
  bin/libtdjson.dll               lib/libtdjson.so.<ver>           (@rpath install name)
  bin/libstdc++-6.dll, ...        BUILD_INFO.txt                   BUILD_INFO.txt
  BUILD_INFO.txt                  LICENSE_1_0.txt                  LICENSE_1_0.txt
  LICENSE_1_0.txt
```

### Постоянные ссылки на latest

В каждом релизе PUBLISHятся копии без версии в имени — удобно дёргать из скриптов и CI:

```
https://github.com/rxzsu/tdjson-builds/releases/latest/download/tdjson-windows-x64.zip
https://github.com/rxzsu/tdjson-builds/releases/latest/download/tdjson-linux-x64.tar.gz
https://github.com/rxzsu/tdjson-builds/releases/latest/download/tdjson-linux-x64-musl.tar.gz
https://github.com/rxzsu/tdjson-builds/releases/latest/download/tdjson-macos-arm64.tar.gz
https://github.com/rxzsu/tdjson-builds/releases/latest/download/SHA256SUMS
```

```bash
BASE=https://github.com/rxzsu/tdjson-builds/releases/latest/download
curl -fsSLO "$BASE/SHA256SUMS"
curl -fsSLO "$BASE/tdjson-linux-x64.tar.gz"
grep tdjson-linux-x64.tar.gz SHA256SUMS | sha256sum -c -
```

### Политика релизов

Ежедневный cron сначала ищет в `tdlib/td` новые теги версий (`v1.8.x`): если для тега ещё нет релиза, собирается он (приоритетнее master). Если новых тегов нет, проверяется upstream master и сборка запускается, только если появились новые коммиты **и** выполнено хотя бы одно условие:

- с прошлого master-релиза набралось **10 новых коммитов**;
- прошлому релизу **3 дня** или больше.

Нет новых коммитов — ничего не собирается. Upstream-теги версий собираются один раз, при первом появлении.

Ручной запуск (`workflow_dispatch`):

| Вход | По умолчанию | Смысл |
|---|---|---|
| `ref` | `master` | Ref TDLib: `master` или тег/версия вроде `1.8.72` |
| `force` | `false` | Пересобрать и перезалить, даже если релиз уже есть |
| `min_commits` | `10` | Порог новых коммитов для master (можно `0`) |
| `max_age_days` | `3` | Максимальный возраст прошлого релиза до пересборки (можно `0`) |

### Использование

**C** — распаковать архив, затем:

```bash
# Windows (MinGW): bin/*.dll рядом с app.exe
gcc app.c -Iinclude -Llib -ltdjson -o app.exe

# Linux (glibc или musl)
gcc app.c -Iinclude -Llib -ltdjson -Wl,-rpath,'$ORIGIN/lib' -o app

# macOS arm64 (Apple Silicon)
clang app.c -Iinclude -Llib -ltdjson -Wl,-rpath,@loader_path/lib -o app

```

**Rust** (`build.rs` + `src/main.rs`):

```rust
// build.rs
fn main() {
    println!("cargo:rustc-link-search=native=./tdlib/lib");
    println!("cargo:rustc-link-lib=tdjson");
}

// src/main.rs
use std::ffi::{c_char, c_void, CStr};
unsafe extern "C" {
    fn td_json_client_create() -> *mut c_void;
    fn td_json_client_execute(c: *mut c_void, req: *const c_char) -> *const c_char;
    fn td_json_client_destroy(c: *mut c_void);
}
fn main() {
    unsafe {
        let c = td_json_client_create();
        let req = b"{\"@type\":\"getOption\",\"name\":\"version\"}\0";
        let r = td_json_client_execute(c, req.as_ptr().cast());
        println!("{:?}", CStr::from_ptr(r));
        td_json_client_destroy(c);
    }
}
```

**Go (cgo)**:

```go
package main
/*
#cgo CFLAGS: -I./tdlib/include
#cgo LDFLAGS: -L./tdlib/lib -ltdjson
#include <stdlib.h>
#include <td/telegram/td_json_client.h>
*/
import "C"
import "unsafe"

func main() {
    c := C.td_json_client_create()
    req := C.CString(`{"@type":"getOption","name":"version"}`)
    defer C.free(unsafe.Pointer(req))
    println(C.GoString(C.td_json_client_execute(c, req)))
    C.td_json_client_destroy(c)
}
```

**Python (ctypes)**:

```python
import ctypes, glob, json
path = (glob.glob("./tdlib/lib/libtdjson.so*")
        or glob.glob("./tdlib/lib/*.dylib")
        or glob.glob("./tdlib/bin/libtdjson.dll"))[0]
lib = ctypes.CDLL(path)
lib.td_json_client_create.restype = ctypes.c_void_p
lib.td_json_client_execute.argtypes = [ctypes.c_void_p, ctypes.c_char_p]
lib.td_json_client_execute.restype = ctypes.c_char_p
lib.td_json_client_destroy.argtypes = [ctypes.c_void_p]
c = lib.td_json_client_create()
print(json.loads(lib.td_json_client_execute(c, b'{"@type":"getOption","name":"version"}')))
lib.td_json_client_destroy(c)
```

> На Windows `bin/*.dll` должны лежать рядом с исполняемым файлом или быть в `PATH`; для Rust/Go линкуется `lib/libtdjson.dll.a`.

### Совместимость

- **Linux glibc** — Ubuntu 24.04 (glibc 2.39, gcc 13): Ubuntu 24.04/26.04, Debian 13, RHEL 10+ и др. с glibc >= 2.39. Системные `libssl.so.3`, `libcrypto.so.3`, `libz.so.1`. Для более старых дистрибутивов бери musl-сборку `tdjson-linux-x64-musl.tar.gz` (или поменяй `runs-on` джобы `linux` на `ubuntu-22.04`).
- **Linux musl** — Alpine 3.22: OpenSSL 3 и zlib из Alpine (собраны под musl), внешние зависимости — musl libc, `libstdc++`/`libgcc`, `libssl.so.3`, `libcrypto.so.3`, `libz.so.1`. Работает на musl-дистрибутивах (Alpine и т.п.) без glibc; на целевой системе нужны OpenSSL 3 и zlib.
- **macOS** — собрана на macOS 26 под arm64 (Apple Silicon). OpenSSL 3 из Homebrew (динамически), системный zlib, install name `@rpath/libtdjson*.dylib`.
- **Windows** — MSYS2 UCRT64 gcc (базовый x86-64, UCRT), OpenSSL и zlib статически, рантайм-DLL MinGW приложены.

`BUILD_INFO.txt` в каждом архиве хранит точные версии тулчейна.

### Как ускорена сборка

- **ccache** + кэш GitHub Actions отдельно для каждой платформы, ключ по коммиту; `restore` из свежего кэша той же платформы, `save` даже при упавшей сборке (`CCACHE_COMPILERCHECK=content`, `CCACHE_NOHASHDIR=1`, `CCACHE_MAXSIZE=2G`).
- **Кэш пакетов MSYS2** через `msys2/setup-msys2` (`cache: true`, `update: false`).
- Собирается только target `tdjson` (без тестов и статических либ), LTO off.
- Все 4 сборки собираются параллельно; релиз публикуется, только если все билды успешны.
- Сам репо чекаутится depth-1 (нужен для composite-действий `.github/actions`), TDLib — отдельным depth-1 fetch upstream-коммита; fetch и smoke-тест вынесены в общие composite-действия.

### Лицензия

Бинарники — сборки [TDLib](https://github.com/tdlib/td) под Boost Software License 1.0 (`LICENSE_1_0.txt` лежит в каждом архиве). Скрипты сборки в репо — под той же лицензией (`LICENSE`).

---

## English

[RU](#русский) | **EN**

> ⭐ Find these builds useful? Star the repo — it helps others discover them.

Prebuilt [TDLib](https://github.com/tdlib/td) `tdjson` shared libraries for **Windows x64**, **Linux x64 (glibc and musl)** and **macOS arm64**, rebuilt automatically from upstream `tdlib/td` master; new upstream `v1.8.x` tags are built once, when first seen.

### What you get

Every release (`tdlib-v<version>-<sha>` for master builds, `tdlib-v<version>` for upstream tags) ships:

| Asset | Platform | Toolchain |
|---|---|---|
| `tdlib-v<ver>-windows-x64.zip` | Windows x64 | MinGW-w64 UCRT64 (MSYS2), gcc |
| `tdlib-v<ver>-linux-x64.tar.gz` | Linux x64, glibc | gcc (Ubuntu 24.04) |
| `tdlib-v<ver>-linux-x64-musl.tar.gz` | Linux x64, musl | gcc (Alpine 3.22) |
| `tdlib-v<ver>-macos-arm64.tar.gz` | macOS arm64 (Apple Silicon) | clang (macos-26) |
| `SHA256SUMS` | — | verify with `sha256sum -c SHA256SUMS` |

All builds: `Release`, LTO off, only the `tdjson` target, stripped, smoke-tested on the unpacked archive (`td_json_client_create` + `getOption "version"`).

Every release is attested with build provenance (Sigstore) for the stable assets — verify with `gh attestation verify tdjson-linux-x64.tar.gz --repo rxzsu/tdjson-builds`.

```
tdlib-v<ver>-windows-x64/       tdlib-v<ver>-linux-x64[-musl]/   tdlib-v<ver>-macos-arm64/
  include/td/telegram/            include/td/telegram/             include/td/telegram/
  lib/libtdjson.dll.a             lib/libtdjson.so                 lib/libtdjson*.dylib*
  bin/libtdjson.dll               lib/libtdjson.so.<ver>           (@rpath install name)
  bin/libstdc++-6.dll, ...        BUILD_INFO.txt                   BUILD_INFO.txt
  BUILD_INFO.txt                  LICENSE_1_0.txt                  LICENSE_1_0.txt
  LICENSE_1_0.txt
```

### Stable latest links

Every release also publishes unversioned copies — convenient for scripts and CI:

```
https://github.com/rxzsu/tdjson-builds/releases/latest/download/tdjson-windows-x64.zip
https://github.com/rxzsu/tdjson-builds/releases/latest/download/tdjson-linux-x64.tar.gz
https://github.com/rxzsu/tdjson-builds/releases/latest/download/tdjson-linux-x64-musl.tar.gz
https://github.com/rxzsu/tdjson-builds/releases/latest/download/tdjson-macos-arm64.tar.gz
https://github.com/rxzsu/tdjson-builds/releases/latest/download/SHA256SUMS
```

```bash
BASE=https://github.com/rxzsu/tdjson-builds/releases/latest/download
curl -fsSLO "$BASE/SHA256SUMS"
curl -fsSLO "$BASE/tdjson-linux-x64.tar.gz"
grep tdjson-linux-x64.tar.gz SHA256SUMS | sha256sum -c -
```

### Release policy

A daily scheduled workflow first looks for new upstream version tags (`v1.8.x`) in `tdlib/td`: if a tag has no release yet, it is built (takes priority over master). Otherwise upstream master is checked and a build runs only when there is something new **and** one of:

- at least **10 new upstream commits** since the last master release, or
- the last release is **3 days old** or more.

No new commits — nothing is built. Upstream version tags are built once, when first seen.

Manual runs (`workflow_dispatch`):

| Input | Default | Meaning |
|---|---|---|
| `ref` | `master` | TDLib ref: `master` or a tag/version like `1.8.72` |
| `force` | `false` | Rebuild and re-upload even if the release already exists |
| `min_commits` | `10` | Commit threshold for master (`0` allowed) |
| `max_age_days` | `3` | Max age of the last release before rebuilding (`0` allowed) |

### Usage

**C** — unpack the archive, then:

```bash
# Windows (MinGW): put bin/*.dll next to app.exe
gcc app.c -Iinclude -Llib -ltdjson -o app.exe

# Linux (glibc or musl)
gcc app.c -Iinclude -Llib -ltdjson -Wl,-rpath,'$ORIGIN/lib' -o app

# macOS arm64 (Apple Silicon)
clang app.c -Iinclude -Llib -ltdjson -Wl,-rpath,@loader_path/lib -o app

```

**Rust** (`build.rs` + `src/main.rs`):

```rust
// build.rs
fn main() {
    println!("cargo:rustc-link-search=native=./tdlib/lib");
    println!("cargo:rustc-link-lib=tdjson");
}

// src/main.rs
use std::ffi::{c_char, c_void, CStr};
unsafe extern "C" {
    fn td_json_client_create() -> *mut c_void;
    fn td_json_client_execute(c: *mut c_void, req: *const c_char) -> *const c_char;
    fn td_json_client_destroy(c: *mut c_void);
}
fn main() {
    unsafe {
        let c = td_json_client_create();
        let req = b"{\"@type\":\"getOption\",\"name\":\"version\"}\0";
        let r = td_json_client_execute(c, req.as_ptr().cast());
        println!("{:?}", CStr::from_ptr(r));
        td_json_client_destroy(c);
    }
}
```

**Go (cgo)**:

```go
package main
/*
#cgo CFLAGS: -I./tdlib/include
#cgo LDFLAGS: -L./tdlib/lib -ltdjson
#include <stdlib.h>
#include <td/telegram/td_json_client.h>
*/
import "C"
import "unsafe"

func main() {
    c := C.td_json_client_create()
    req := C.CString(`{"@type":"getOption","name":"version"}`)
    defer C.free(unsafe.Pointer(req))
    println(C.GoString(C.td_json_client_execute(c, req)))
    C.td_json_client_destroy(c)
}
```

**Python (ctypes)**:

```python
import ctypes, glob, json
path = (glob.glob("./tdlib/lib/libtdjson.so*")
        or glob.glob("./tdlib/lib/*.dylib")
        or glob.glob("./tdlib/bin/libtdjson.dll"))[0]
lib = ctypes.CDLL(path)
lib.td_json_client_create.restype = ctypes.c_void_p
lib.td_json_client_execute.argtypes = [ctypes.c_void_p, ctypes.c_char_p]
lib.td_json_client_execute.restype = ctypes.c_char_p
lib.td_json_client_destroy.argtypes = [ctypes.c_void_p]
c = lib.td_json_client_create()
print(json.loads(lib.td_json_client_execute(c, b'{"@type":"getOption","name":"version"}')))
lib.td_json_client_destroy(c)
```

> On Windows, `bin/*.dll` must sit next to the executable or be in `PATH`; Rust/Go link against `lib/libtdjson.dll.a`.

### Compatibility notes

- **Linux glibc** — built on Ubuntu 24.04 (glibc 2.39, gcc 13): Ubuntu 24.04/26.04, Debian 13, RHEL 10+ and other distros with glibc >= 2.39. Needs system `libssl.so.3`, `libcrypto.so.3`, `libz.so.1`. For older distros use the musl build `tdjson-linux-x64-musl.tar.gz` (or change `runs-on` of the `linux` job to `ubuntu-22.04`).
- **Linux musl** — built in Alpine 3.22: OpenSSL 3 and zlib from Alpine (musl-built); external deps are musl libc, `libstdc++`/`libgcc`, `libssl.so.3`, `libcrypto.so.3`, `libz.so.1`. Runs on musl distros (Alpine, etc.) without glibc; the target needs OpenSSL 3 and zlib.
- **macOS** — built on macOS 26 for arm64 (Apple Silicon). Dynamic Homebrew OpenSSL 3, system zlib, `@rpath/libtdjson*.dylib` install name.
- **Windows** — MSYS2 UCRT64 gcc (x86-64 baseline, UCRT), OpenSSL/zlib linked statically, MinGW runtime DLLs bundled.

`BUILD_INFO.txt` in each archive records the exact toolchain versions used.

### How the build is sped up

- **ccache** + GitHub Actions cache per platform, keyed by commit; `restore` from the newest cache of the same platform, `save` even when the build fails (`CCACHE_COMPILERCHECK=content`, `CCACHE_NOHASHDIR=1`, `CCACHE_MAXSIZE=2G`).
- **MSYS2 package cache** via `msys2/setup-msys2` (`cache: true`, `update: false`).
- Only the `tdjson` target is compiled (no tests, no static libs), LTO off.
- All 4 builds run in parallel; the release job only runs when every build succeeds.
- The repo itself is checked out depth-1 (needed for the composite actions in `.github/actions`); TDLib is fetched separately with a depth-1 fetch of the upstream commit; fetching and the smoke test live in shared composite actions.

### License

Binaries are builds of [TDLib](https://github.com/tdlib/td), licensed under the Boost Software License 1.0 (`LICENSE_1_0.txt` is included in every archive). The build scripts in this repo are under the same license (`LICENSE`).
