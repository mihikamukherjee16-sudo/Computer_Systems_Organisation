#include <stddef.h>
#include <stdint.h>

typedef struct {
  size_t len;
  char *buf;
} arr_with_length;

typedef struct {
  /**
   * You may assume that all processes will either return normally or due to the
   * receipt of a signal that was not caught. If a process terminated normally,
   * the returncode shall be the return code of the process. Otherwise, the
   * return code shall be the negation of the the number of the signal that
   * caused the termination of the child process.
   */
  int returncode;

  /**
   * If an error occurs while forking the process, this flag
   * shall be set, `returncode` should be set to 0, and (if created)
   * any child process should be killed. This flag will also be set if a waitpid
   * error that is not an EINTR occurs or a pipe error occurs. In general, only
   * errors that occur in the parent process need to be handled by this flag.
   * The behavior of launch errors that occur in the child process is undefined.
   */
  bool parent_error;
} completed_process_result;

/**
 * Run a subprocess located at path `path` with the args specified in
 * `args`. Each argument is a null-terminated cstring. In addition, users may
 * specify environment variables using env. If `env` is a null pointer, then
 * the environment should be inherited from the parent process. `cwd` controls
 * the current working directory. If `cwd` is null, then the working directory
 * of the parent is inherited. The `input` argument stores a string of length
 * `len` that should be piped to child processes STDIN. We note that `input` is
 * a length-prefixed string and not a null-terminated cstring. If length is
 * zero, then no input handling is necessary.
 */
completed_process_result subprocess_run(const char *path, char *const args[],
                                        char *const env[], const char *cwd,
                                        arr_with_length input);