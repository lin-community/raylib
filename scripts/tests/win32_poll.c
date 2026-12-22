// Exercise the embedded GLFW event loop without creating an OS window.
// Include the real types before substituting the Win32 calls used by polling.
#define _GLFW_WIN32
#include "external/glfw/src/internal.h"
#include <stdio.h>

static HWND active;
static int heldKey;
static unsigned propertyReads;

static HANDLE windowProperty(HWND handle)
{
    // Test HWNDs are addresses of live fixtures, even for an unrelated
    // instance. A regression is observable without dereferencing bad memory.
    ++propertyReads;
    return (HANDLE) handle;
}

#define PeekMessageW(...) FALSE
#define GetActiveWindow() active
#define GetPropW(hwnd, name) windowProperty(hwnd)
#define GetKeyState(key) ((key) == heldKey ? (SHORT) 0x8000 : 0)
#include "rglfw.c"

#define CHECK(expr) do { if (!(expr)) { \
    fprintf(stderr, "win32_poll line %d failed: %s\n", __LINE__, #expr); \
    return 1; \
} } while (0)

int main(void)
{
    _GLFWwindow first = {0}, second = {0}, foreign = {0};
    first.win32.handle = (HWND) &first;
    second.win32.handle = (HWND) &second;
    foreign.win32.handle = (HWND) &foreign;
    first.next = &second;
    first.keys[GLFW_KEY_LEFT_SHIFT] = GLFW_PRESS;
    second.keys[GLFW_KEY_LEFT_SHIFT] = GLFW_PRESS;
    foreign.keys[GLFW_KEY_LEFT_SHIFT] = GLFW_PRESS;

    active = foreign.win32.handle;
    _glfwPollEventsWin32(); // Empty list
    CHECK(foreign.keys[GLFW_KEY_LEFT_SHIFT] == GLFW_PRESS);
    _glfw.windowListHead = &first;
    _glfwPollEventsWin32(); // Other instance
    CHECK(foreign.keys[GLFW_KEY_LEFT_SHIFT] == GLFW_PRESS);
    active = NULL;
    _glfwPollEventsWin32();
    CHECK(first.keys[GLFW_KEY_LEFT_SHIFT] == GLFW_PRESS);
    CHECK(second.keys[GLFW_KEY_LEFT_SHIFT] == GLFW_PRESS);

    active = second.win32.handle;
    heldKey = VK_LSHIFT;
    _glfwPollEventsWin32();
    CHECK(second.keys[GLFW_KEY_LEFT_SHIFT] == GLFW_PRESS);
    heldKey = 0;
    _glfwPollEventsWin32();
    CHECK(second.keys[GLFW_KEY_LEFT_SHIFT] == GLFW_RELEASE);
    CHECK(first.keys[GLFW_KEY_LEFT_SHIFT] == GLFW_PRESS);
    active = first.win32.handle;
    _glfwPollEventsWin32();
    CHECK(first.keys[GLFW_KEY_LEFT_SHIFT] == GLFW_RELEASE);

    _glfw.windowListHead = &second;
    first.keys[GLFW_KEY_LEFT_SUPER] = GLFW_PRESS;
    _glfwPollEventsWin32(); // Removed while the handle is still active
    CHECK(first.keys[GLFW_KEY_LEFT_SUPER] == GLFW_PRESS);
    CHECK(propertyReads == 0);
    puts("PASS: GLFW Win32 event polling and modifier releases");
    return 0;
}
