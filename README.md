# ringlog

Zero-allocation C99 fixed-capacity ring buffer logger for embedded systems, firmware, and low-latency CLI tools. Uses caller-owned static or stack buffers with zero `malloc` calls.

## Build & Test

```bash
make test
```

## Quickstart

```c
#include "ringlog.h"
#include <stdio.h>

int main(void) {
    ringlog_entry_t storage[16];
    ringlog_t log;
    ringlog_init(&log, storage, 16, RINGLOG_INFO);

    ringlog_write(&log, RINGLOG_INFO, 1000, "System initialized");
    ringlog_write(&log, RINGLOG_WARN, 1050, "Temp high: %d C", 82);

    ringlog_entry_t entry;
    while (ringlog_pop(&log, &entry)) {
        printf("[%s] %s\n", ringlog_level_str(entry.level), entry.message);
    }
    return 0;
}
```

## Limitations

Messages are truncated at 127 bytes. The logger is not thread-safe; add your own locking if needed.

## Roadmap

- JSON line formatter
- CMake install target
- Optional mutex hook callbacks

## Contributing & Security

- Read [CONTRIBUTING.md](CONTRIBUTING.md) before opening a Pull Request.
- Report vulnerabilities privately following [SECURITY.md](SECURITY.md).
