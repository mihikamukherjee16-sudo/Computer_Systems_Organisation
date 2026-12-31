#define _POSIX_SOURCE

#include "subprocess.h"
#include <errno.h>
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>


static void close_quiet(int fd) {
  if (fd >= 0) {
    close(fd);
  }
}

static void kill_and_reap(pid_t pid) {
  int status;
  pid_t r;
  kill(pid, SIGKILL);
  do {
    r = waitpid(pid, &status, 0);
  } while (r == -1 && errno == EINTR);
}


completed_process_result subprocess_run(const char *path, char *const args[],
                                        char *const env[], const char *cwd,
                                        arr_with_length input) {

      completed_process_result result;
  result.returncode = 0;
  result.parent_error = false;

  int pipefd[2] = {-1, -1};
  bool has_input = (input.len != 0);

  if (has_input) {
    if (pipe(pipefd) == -1) {
      result.parent_error = true;
      return result;
    }
  }

  pid_t pid = fork();
  if (pid == -1) {
    close_quiet(pipefd[0]);
    close_quiet(pipefd[1]);
    result.parent_error = true;
    return result;
  }

  if (pid == 0) {
    if (has_input) {
      close(pipefd[1]);
      if (dup2(pipefd[0], STDIN_FILENO) == -1) {
        _exit(127);
      }
      close(pipefd[0]);
    }

    if (cwd != NULL) {
      if (chdir(cwd) == -1) {
        _exit(127);
      }
    }

    if (env != NULL) {
      execve(path, args, env);
    } else {
      execv(path, args);
    }

    _exit(127);
  }

  bool write_failed = false;

  if (has_input) {
    close_quiet(pipefd[0]);

    size_t total = 0;
    while (total < input.len) {
      ssize_t n;
      do {
        n = write(pipefd[1], input.buf + total, input.len - total);
      } while (n == -1 && errno == EINTR);

      if (n == -1) {
        write_failed = true;
        break;
      }
      total += (size_t)n;
    }

    close_quiet(pipefd[1]);
  }

  if (write_failed) {
    kill_and_reap(pid);
    result.returncode = 0;
    result.parent_error = true;
    return result;
  }

  int status = 0;
  pid_t w;
  do {
    w = waitpid(pid, &status, 0);
  } while (w == -1 && errno == EINTR);

  if (w == -1) {
    result.returncode = 0;
    result.parent_error = true;
    return result;
  }

  if (WIFSIGNALED(status)) {
    result.returncode = -WTERMSIG(status);
  } else if (WIFEXITED(status)) {
    result.returncode = WEXITSTATUS(status);
  }

  return result;



}