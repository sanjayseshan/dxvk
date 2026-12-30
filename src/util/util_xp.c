/* NVX: Windows XP lacks GetTickCount64, which mingw's winpthreads imports.
 * Defining the import slot here keeps kernel32's Vista export out of the DLL. */
#include <windows.h>

static ULONGLONG WINAPI NvxGetTickCount64(void) {
  static volatile LONG lock;
  static DWORD last, high;
  ULONGLONG now;
  DWORD low;

  while (InterlockedExchange(&lock, 1))
    Sleep(0);
  low = GetTickCount();
  if (low < last)
    high++;
  last = low;
  now = ((ULONGLONG)high << 32) | low;
  InterlockedExchange(&lock, 0);
  return now;
}

#ifndef _WIN64
void *nvxImpGetTickCount64 __asm__("__imp__GetTickCount64@0") = (void *)NvxGetTickCount64;
#else
void *nvxImpGetTickCount64 __asm__("__imp_GetTickCount64") = (void *)NvxGetTickCount64;
#endif
