#undef NDEBUG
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

static void test_truncation_and_invalid_arguments(void) {
    ringlog_entry_t storage[1];
    ringlog_t log;
    char longer[300];
    ringlog_entry_t out;

    assert(!ringlog_init(&log, storage, 0, RINGLOG_DEBUG));
    assert(!ringlog_init(&log, NULL, 1, RINGLOG_DEBUG));
    assert(ringlog_init(&log, storage, 1, RINGLOG_DEBUG));

    memset(longer, 'x', sizeof(longer) - 1);
    longer[sizeof(longer) - 1] = '\0';
    assert(ringlog_write(&log, RINGLOG_INFO, 1, "%s", longer));
    assert(ringlog_pop(&log, &out));
    assert(strlen(out.message) == sizeof(out.message) - 1);
    assert(!ringlog_pop(&log, NULL));
}

int main(void) {
    test_write_and_pop();
    test_overwrite_oldest_when_full();
    test_truncation_and_invalid_arguments();
    printf("All ringlog C99 tests passed!\n");
    return 0;
}
