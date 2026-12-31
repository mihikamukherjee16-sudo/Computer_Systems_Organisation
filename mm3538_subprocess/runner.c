#include "subprocess.h"

int main() {
  subprocess_run("/bin/ls", (char *const[]){"ls", "-la", NULL}, nullptr,
                 nullptr, (arr_with_length){.len = 0, .buf = nullptr});
}
