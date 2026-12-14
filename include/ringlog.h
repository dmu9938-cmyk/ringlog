#ifndef RINGLOG_H
#define RINGLOG_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    RINGLOG_DEBUG = 0,
    RINGLOG_INFO = 1,
    RINGLOG_WARN = 2,
    RINGLOG_ERROR = 3
} ringlog_level_t;

typedef struct {
    ringlog_level_t level;
    uint64_t timestamp_ms;
    char message[128];
} ringlog_entry_t;

typedef struct {
    ringlog_entry_t *buffer;
    size_t capacity;
    size_t head;
    size_t count;
    uint64_t dropped_total;
    ringlog_level_t min_level;
} ringlog_t;

/**
 * Initialize a ring buffer logger using caller-provided static or stack memory.
 * Performs zero heap allocations.
 */
bool ringlog_init(ringlog_t *log, ringlog_entry_t *storage, size_t capacity, ringlog_level_t min_level);

/**
 * Push a formatted log entry into the ring buffer.
 * Overwrites the oldest entry if the buffer is full.
 * Messages longer than 127 bytes are truncated.
 * Returns false if the level is below min_level or an argument is invalid.
 * Not thread-safe: add your own locking if writers and readers run concurrently.
 */
bool ringlog_write(ringlog_t *log, ringlog_level_t level, uint64_t timestamp_ms, const char *fmt, ...)
#if defined(__GNUC__)
    __attribute__((format(printf, 4, 5)))
#endif
    ;

/**
 * Pop the oldest log entry from the ring buffer.
 * Returns false if the buffer is empty.
 */
bool ringlog_pop(ringlog_t *log, ringlog_entry_t *out_entry);

/**
 * Return the current number of unread entries in the ring buffer.
 */
size_t ringlog_size(const ringlog_t *log);

/**
 * Convert a log level enum to a short uppercase string ("DEBUG", "INFO", "WARN", "ERROR").
 */
const char *ringlog_level_str(ringlog_level_t level);

#ifdef __cplusplus
}
#endif

#endif /* RINGLOG_H */
