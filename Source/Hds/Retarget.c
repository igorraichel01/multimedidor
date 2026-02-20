/******************************************************************************/
/* RETARGET.C: Newlib syscall stubs for GCC / arm-none-eabi                   */
/*                                                                            */
/* Replaces the original Keil-specific retarget layer so the project         */
/* compiles with arm-none-eabi-gcc.  The same UART output is preserved.      */
/******************************************************************************/
#include <errno.h>
#include <sys/stat.h>
#include <sys/unistd.h>
#include "stm32f4xx_hal.h"
#include "main.h"

/* Redirect standard output / error to UART1 */
int _write(int fd, char *buf, int len)
{
    if (fd == STDOUT_FILENO || fd == STDERR_FILENO) {
        HAL_UART_Transmit(&huart1, (uint8_t *)buf, (uint16_t)len, HAL_MAX_DELAY);
        return len;
    }
    errno = EBADF;
    return -1;
}

/* Minimal _read stub (no input device configured) */
int _read(int fd, char *buf, int len)
{
    (void)fd; (void)buf; (void)len;
    return 0;
}

/* Required by newlib when no OS is present */
void _exit(int status)
{
    (void)status;
    while (1) {}
}

int _getpid(void) { return 1; }

int _kill(int pid, int sig)
{
    (void)pid; (void)sig;
    errno = EINVAL;
    return -1;
}

int _fstat(int fd, struct stat *st)
{
    (void)fd;
    st->st_mode = S_IFCHR;
    return 0;
}

int _isatty(int fd)
{
    (void)fd;
    return 1;
}

int _lseek(int fd, int ptr, int dir)
{
    (void)fd; (void)ptr; (void)dir;
    return 0;
}

int _close(int fd)
{
    (void)fd;
    return -1;
}

/* Heap allocation: newlib _sbrk uses this to grow the heap.
 * The linker script defines _end (end of .bss) and _estack (top of RAM).
 */
extern char _end;
extern char _estack;

void *_sbrk(int incr)
{
    static char *heap_end = &_end;
    char *prev_heap_end = heap_end;

    if (heap_end + incr > &_estack) {
        errno = ENOMEM;
        return (void *)-1;
    }
    heap_end += incr;
    return (void *)prev_heap_end;
}

