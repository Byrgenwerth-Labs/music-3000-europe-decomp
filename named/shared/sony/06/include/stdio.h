#ifndef STDIO_H
#define STDIO_H

/* newlib stream from the game project's include/types.h. */
typedef long _fpos_t;
struct __sbuf {
    unsigned char *_base;
    int _size;
};
typedef struct __sFILE {
    unsigned char *_p;
    int _r, _w;
    short _flags, _file;
    struct __sbuf _bf;
    int _lbfsize;
    void *_cookie;
    int (*_read)();
    int (*_write)();
    _fpos_t (*_seek)();
    int (*_close)();
    struct __sbuf _ub;
    unsigned char *_up;
    int _ur;
    unsigned char _ubuf[3], _nbuf[1];
    struct __sbuf _lb;
    int _blksize, _offset;
    struct _reent *_data;
} FILE;
int write(int fd, const void *data, unsigned int size);
#endif
