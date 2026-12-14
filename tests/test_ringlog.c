#include "ringlog.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static void test_write_and_pop(void) {
    ringlog_entry_t storage[4];
    ringlog_t log;
    assert(ringlog_init(&log, storage, 4, RINGLOG_INFO));

    assert(!ringlog_write(&log, RINGLOG_DEBUG, 100, "ignored debug"));
    assert(ringlog_write(&log, RINGLOG_INFO, 200, "boot code=%d", 42));
    assert(ringlog_write(&log, RINGLOG_ERROR, 300, "sensor fault"));
    assert(ringlog_size(&log) == 2);

    ringlog_entry_t out;
    assert(ringlog_pop(&log, &out));
    assert(out.level == RINGLOG_INFO);
    assert(out.timestamp_ms == 200);
    assert(strcmp(out.message, "boot code=42") == 0);

    assert(ringlog_pop(&log, &out));
    assert(out.level == RINGLOG_ERROR);
    assert(ringlog_size(&log) == 0);
    assert(!ringlog_pop(&log, &out));
}

static void test_overwrite_oldest_when_full(void) {
    ringlog_entry_t storage[2];
    ringlog_t log;
    assert(ringlog_init(&log, storage, 2, RINGLOG_DEBUG));

    assert(ringlog_write(&log, RINGLOG_INFO, 1, "first"));
    assert(ringlog_write(&log, RINGLOG_INFO, 2, "second"));
    assert(ringlog_write(&log, RINGLOG_WARN, 3, "third"));

    assert(log.dropped_total == 1);
    assert(ringlog_size(&log) == 2);

    ringlog_entry_t out;
    assert(ringlog_pop(&log, &out));
    assert(strcmp(out.message, "second") == 0);
    assert(ringlog_pop(&log, &out));
    assert(strcmp(out.message, "third") == 0);
}

int main(void) {
    test_write_and_pop();
    test_overwrite_oldest_when_full();
    printf("All ringlog C99 tests passed!\n");
    return 0;
}
