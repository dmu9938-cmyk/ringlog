#include "ringlog.h"

#include <stdarg.h>
#include <stdio.h>

bool ringlog_init(ringlog_t *log, ringlog_entry_t *storage, size_t capacity, ringlog_level_t min_level) {
    if (log == NULL || storage == NULL || capacity == 0) {
        return false;
    }
    log->buffer = storage;
    log->capacity = capacity;
    log->head = 0;
    log->count = 0;
    log->dropped_total = 0;
    log->min_level = min_level;
    return true;
}

bool ringlog_write(ringlog_t *log, ringlog_level_t level, uint64_t timestamp_ms, const char *fmt, ...) {
    if (log == NULL || log->buffer == NULL || fmt == NULL) {
        return false;
    }
    if (level < log->min_level) {
        return false;
    }

    size_t write_idx = (log->head + log->count) % log->capacity;
    if (log->count == log->capacity) {
        log->head = (log->head + 1) % log->capacity;
        log->dropped_total++;
    } else {
        log->count++;
    }

    ringlog_entry_t *entry = &log->buffer[write_idx];
    entry->level = level;
    entry->timestamp_ms = timestamp_ms;

    va_list args;
    va_start(args, fmt);
    int written = vsnprintf(entry->message, sizeof(entry->message), fmt, args);
    va_end(args);

    if (written < 0) {
        entry->message[0] = '\0';
        return false;
    }
    return true;
}

bool ringlog_pop(ringlog_t *log, ringlog_entry_t *out_entry) {
    if (log == NULL || out_entry == NULL || log->count == 0) {
        return false;
    }
    *out_entry = log->buffer[log->head];
    log->head = (log->head + 1) % log->capacity;
    log->count--;
    return true;
}

size_t ringlog_size(const ringlog_t *log) {
    if (log == NULL) {
        return 0;
    }
    return log->count;
}

const char *ringlog_level_str(ringlog_level_t level) {
    switch (level) {
        case RINGLOG_DEBUG:
            return "DEBUG";
        case RINGLOG_INFO:
            return "INFO";
        case RINGLOG_WARN:
            return "WARN";
        case RINGLOG_ERROR:
            return "ERROR";
        default:
            return "UNKNOWN";
    }
}
