#include <cstdlib>
#include <mutex>
#include <vector>

namespace {

std::mutex g_quick_exit_mutex;
std::vector<void (*)()> g_quick_exit_handlers;

}  // namespace

extern "C" {

int at_quick_exit(void (*func)(void)) {
  if (!func) {
    return -1;
  }
  std::lock_guard<std::mutex> lock(g_quick_exit_mutex);
  g_quick_exit_handlers.push_back(func);
  return 0;
}

void quick_exit(int status) __attribute__((noreturn));
void quick_exit(int status) {
  std::vector<void (*)()> handlers;
  {
    std::lock_guard<std::mutex> lock(g_quick_exit_mutex);
    handlers = g_quick_exit_handlers;
  }
  for (auto it = handlers.rbegin(); it != handlers.rend(); ++it) {
    (*it)();
  }
  _Exit(status);
}

}
