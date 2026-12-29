/* Nikon D610, firmware C 1.04 (b1310_104.bin): the firmware's own routines, by address.
 *
 * Found by reading the disassembly. open, read, write, create, close and seek
 * are worked out from how the firmware itself calls them (the Picture Control
 * files, the flash backup file), and all are used on a real D610 since December 2026.
 */
#ifndef FW_D610_104_H
#define FW_D610_104_H
#define FW_OPEN     0x0016E3B2  /* int open(const char *path, int mode, int)       < 0: failed */
#define FW_CLOSE    0x0016E3EA  /* int close(int fd) */
#define FW_READ     0x0016E44E  /* int read(int fd, void *, int size, int *got)    0: fine */
#define FW_WRITE    0x0016E4AC  /* int write(int fd, const void *, int size, int *put) 0: fine */
#define FW_SEEK     0x0016E536  /* int seek(int fd, int offset, int whence, int *at) 0: fine */
#define FW_CREATE   0x0016E5C2  /* int create(const char *path, int)               < 0: failed */
#ifndef __ASSEMBLER__
#define fw_open     ((int (*)(const char *, int, int)) FW_OPEN)
#define fw_close    ((int (*)(int)) FW_CLOSE)
#define fw_read     ((int (*)(int, void *, int, int *)) FW_READ)
#define fw_write    ((int (*)(int, const void *, int, int *)) FW_WRITE)
#define fw_seek     ((int (*)(int, int, int, int *)) FW_SEEK)
#define fw_create   ((int (*)(const char *, int)) FW_CREATE)
#endif
#endif
