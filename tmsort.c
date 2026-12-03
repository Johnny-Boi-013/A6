/**
 * Threaded Merge Sort
 *
 * Implements concurrent merge sort using POSIX threads
 * and recursive thread budgeting.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <assert.h>
#include <pthread.h>
#include <unistd.h>
#include <limits.h>

#include "timing.h"

#define tty_printf(...) \
  (isatty(1) && isatty(0) ? printf(__VA_ARGS__) : 0)

#ifndef SHUSH
#define log(...) (fprintf(stderr, __VA_ARGS__))
#else
#define log(...)
#endif

/** The number of threads to be used for sorting. Default: 1 */
static int thread_count = 1;

/**
 * Arguments for a threaded merge sort operation.
 *
 * The range [from, to) identifies the slice being sorted.
 * The thread budget includes the thread executing the operation.
 */
typedef struct {
  long *nums;
  long *target;
  int from;
  int to;
  int threads;
} sort_args_t;

/* Forward declaration of the recursive sorting function. */
void merge_sort_aux(long nums[], int from, int to,
                    long target[], int threads);

/**
 * Print the given array of longs, an element per line.
 *
 * Assumes array contains at least count valid elements
 * and count is nonnegative.
 */
void print_long_array(const long *array, int count) {
  for (int i = 0; i < count; ++i) {
    printf("%ld\n", array[i]);
  }
}

/**
 * Merge two sorted slices of nums into target.
 *
 * Assumes nums[from, mid) and nums[mid, to) are individually
 * sorted, both arrays are distinct and have sufficient capacity,
 * and 0 <= from <= mid <= to.
 *
 * The merged result is stored in target[from, to).
 */
void merge(long nums[], int from, int mid, int to, long target[]) {
  int left = from;
  int right = mid;
  int i = from;

  for (; i < to && left < mid && right < to; i++) {
    if (nums[left] <= nums[right]) {
      target[i] = nums[left];
      left++;
    } else {
      target[i] = nums[right];
      right++;
    }
  }

  if (left < mid) {
    memmove(&target[i], &nums[left], (mid - left) * sizeof(long));
  } else if (right < to) {
    memmove(&target[i], &nums[right], (to - right) * sizeof(long));
  }
}

/**
 * Execute merge sort using the supplied thread arguments.
 *
 * Assumes arg points to a valid sort_args_t structure that
 * remains accessible throughout the operation.
 *
 * Returns NULL because the sorted data is written directly
 * into the shared arrays.
 */
static void *sort_worker(void *arg) {
  sort_args_t *args = arg;

  merge_sort_aux(args->nums, args->from, args->to,
                 args->target, args->threads);

  return NULL;
}

/**
 * Sort two halves concurrently using the given thread budget.
 *
 * The current thread sorts the left half while a new thread
 * sorts the right half. The worker is joined before returning.
 *
 * Assumes threads >= 2, 0 <= from < mid < to, and both
 * arrays contain valid elements throughout the specified range.
 */
static void sort_parallel(long nums[], int from, int mid,
                          int to, long target[], int threads) {
  int left_threads = threads / 2;
  int right_threads = threads - left_threads;

  pthread_t worker;

  sort_args_t args = {
    .nums = target,
    .target = nums,
    .from = mid,
    .to = to,
    .threads = right_threads
  };

  int status = pthread_create(&worker, NULL, sort_worker, &args);

  if (status != 0) {
    /* Fall back to sequential sorting if creation fails. */
    fprintf(stderr, "pthread_create: %s\n", strerror(status));

    merge_sort_aux(target, from, mid, nums, 1);
    merge_sort_aux(target, mid, to, nums, 1);

    return;
  }

  merge_sort_aux(target, from, mid, nums, left_threads);

  /*
   * Join the worker before merging or allowing args
   * to go out of scope.
   */
  status = pthread_join(worker, NULL);

  if (status != 0) {
    fprintf(stderr, "pthread_join: %s\n", strerror(status));
    exit(EXIT_FAILURE);
  }
}

/**
 * Recursively sort the given slice of nums into target.
 *
 * threads is the maximum number of threads available to
 * this operation, including the calling thread.
 *
 * Assumes 0 <= from <= to, threads >= 1, and both arrays
 * are distinct and contain valid elements throughout the
 * specified range.
 *
 * Both arrays must be initialized with the same input
 * before the initial recursive call.
 *
 * Warning: nums gets overwritten.
 */
void merge_sort_aux(long nums[], int from, int to,
                    long target[], int threads) {
  int length = to - from;

  if (length <= 1) {
    return;
  }

  /* Do not allocate more threads than available elements. */
  if (threads > length) {
    threads = length;
  }

  int mid = from + length / 2;

  if (threads <= 1) {
    merge_sort_aux(target, from, mid, nums, 1);
    merge_sort_aux(target, mid, to, nums, 1);
  } else {
    sort_parallel(nums, from, mid, to, target, threads);
  }

  /* Both halves must be sorted before merging. */
  merge(nums, from, mid, to, target);
}

/**
 * Sort the given array and return the sorted version.
 *
 * Assumes count is nonnegative and nums contains at least
 * count valid elements.
 *
 * The result is dynamically allocated and must be freed
 * by the caller.
 *
 * Warning: The source array gets overwritten.
 */
long *merge_sort(long nums[], int count) {
  long *result = calloc(count > 0 ? count : 1, sizeof(long));
  assert(result != NULL);

  if (count > 0) {
    memmove(result, nums, count * sizeof(long));
  }

  merge_sort_aux(nums, 0, count, result, thread_count);

  return result;
}

/**
 * Read the requested number of elements from a file or stdin.
 *
 * Allocates the input array and stores its address in array.
 * The caller is responsible for freeing the allocated array.
 *
 * Assumes the input begins with a nonnegative element count
 * followed by decimal integers.
 *
 * Returns the number of elements successfully read.
 */
int allocate_load_array(int argc, char **argv, long **array) {
  const char *path = argc > 1 ? argv[1] : "-";

  FILE *input = strcmp(path, "-") == 0
                ? stdin : fopen(path, "r");

  if (input == NULL) {
    fprintf(stderr, "Error opening file %s: %s\n",
            path, strerror(errno));
    exit(EXIT_FAILURE);
  }

  size_t count;

  if (fscanf(input, "%zu", &count) != 1 || count > INT_MAX) {
    fprintf(stderr, "Invalid input size.\n");
    exit(EXIT_FAILURE);
  }

  *array = calloc(count > 0 ? count : 1, sizeof(long));
  assert(*array != NULL);

  long element;
  size_t i = 0;

  while (i < count && fscanf(input, "%ld", &element) == 1) {
    (*array)[i++] = element;
  }

  if (input != stdin) {
    fclose(input);
  }

  log("Read %zu items\n", i);

  return (int)i;
}

/**
 * Read and validate the MSORT_THREADS environment variable.
 *
 * Returns the requested positive thread count.
 * Defaults to one thread when the variable is not set.
 * Terminates the program if the supplied value is invalid.
 */
static int get_thread_count(void) {
  const char *value = getenv("MSORT_THREADS");

  if (value == NULL) {
    return 1;
  }

  char *end;
  errno = 0;

  long count = strtol(value, &end, 10);

  if (errno != 0 || end == value || *end != '\0' ||
      count < 1 || count > INT_MAX) {
    fprintf(stderr, "Invalid MSORT_THREADS value: %s\n", value);
    exit(EXIT_FAILURE);
  }

  return (int)count;
}

/**
 * Read the input, sort it using the requested thread count,
 * print the sorted result, and release allocated memory.
 *
 * Returns zero on successful execution.
 */
int main(int argc, char **argv) {
  stopwatch_t timer;

  if (argc > 1 && strcmp(argv[1], "--help") == 0) {
    fprintf(
      stderr,
      "Usage: %s <filename>\n\n"
      "The first line of the file should be a count followed "
      "by that many lines containing\n"
      "a single decimal integer.\n",
      argv[0]
    );

    return 1;
  }

  thread_count = get_thread_count();

  log("Running with %d thread(s). Reading input.\n", thread_count);

  /* Read the input. */
  start_timer(&timer);

  long *array = NULL;
  int count = allocate_load_array(argc, argv, &array);

  stop_timer(&timer);

  log("Array read in %f seconds, beginning sort.\n",
      time_in_secs(&timer));

  /* Sort the array. */
  start_timer(&timer);

  long *result = merge_sort(array, count);

  stop_timer(&timer);

  log("Sorting completed in %f seconds.\n", time_in_secs(&timer));

  /* Print the result. */
  start_timer(&timer);

  print_long_array(result, count);

  stop_timer(&timer);

  log("Array printed in %f seconds.\n", time_in_secs(&timer));

  free(array);
  free(result);

  return 0;
}