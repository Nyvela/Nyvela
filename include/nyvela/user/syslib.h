#ifndef NYV_SYSLIB_H
#define NYV_SYSLIB_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdarg.h>

#define SYS_EXIT 0ULL
#define SYS_WRITE 1ULL
#define SYS_YIELD 2ULL
#define SYS_READ 3ULL
#define SYS_CLEAR 4ULL
#define SYS_IPC_SEND 5ULL
#define SYS_IPC_POLL 6ULL

#define SYS_FS_CREATE 10ULL
#define SYS_FS_WRITE 11ULL
#define SYS_FS_READ 12ULL
#define SYS_FS_LIST 13ULL
#define SYS_FS_SIZE 14ULL

#define SYS_EXEC 20ULL
#define SYS_CREATE_THREAD 21ULL
#define SYS_FREE_THREAD 22ULL

#define SYS_AS_CREATE 30ULL
#define SYS_AS_MAP 31ULL
#define SYS_AS_FREE 32ULL
#define SYS_DMA_ALLOC_PAGE 33ULL
#define SYS_DMA_FREE_PAGE 34ULL

#define SYS_ALLOC_PAGE 40ULL
#define SYS_FREE_PAGE 41ULL
#define SYS_MMAP 42ULL
#define SYS_UNMMAP 43ULL
#define SYS_UNMMAP_AND_FREE 44ULL
#define SYS_MAP_MMIO 45ULL // privileged
#define SYS_PCI_CONF_READ32 46ULL // privileged
#define SYS_GET_SELF_TID 47ULL

#define USER_CODE_VIRT 0x400000ULL
#define USER_STACK_TOP 0x450000ULL
#define USER_STACK_PAGE (USER_STACK_TOP - 0x1000ULL)
#define USER_HEAP_BASE 0x410000ULL

#define USER_MMIO_MIN 0x40000000ULL
#define USER_MMIO_MAX 0x80000000ULL

#define NYVD_PAGES 4ULL
#define NYVD_MAX (NYVD_PAGES * 4096ULL)

#define PROG_BASE 0x500000ULL
#define PROG_PAGES 16ULL
#define PROG_MAX (PROG_PAGES * 4096ULL)
#define PROG_STACK_TOP 0x600000ULL
#define PROG_STACK_PAGE (PROG_STACK_TOP - 0x1000ULL)

static inline uint64_t sys_call(uint64_t nr, uint64_t a1, uint64_t a2,
                                uint64_t a3, uint64_t a4) {
  register uint64_t r10 __asm__("r10") = a4;
  uint64_t ret;

  __asm__ volatile ("int $0x80"
                    : "=a"(ret)
                    : "a"(nr), "D"(a1), "S"(a2), "d"(a3), "r"(r10)
                    : "memory");

  return ret;
}

static inline void sys_exit(int64_t code) {
  sys_call(SYS_EXIT, (uint64_t)code, 0, 0, 0);

  for (;;) {
  }
}

static inline int64_t sys_write(uint64_t fd, const void *buf, uint64_t len) {
  return (int64_t)sys_call(SYS_WRITE, fd, (uint64_t)buf, len, 0);
}

static inline int64_t sys_read(uint64_t fd, void *buf, uint64_t len) {
  return (int64_t)sys_call(SYS_READ, fd, (uint64_t)buf, len, 0);
}

static inline int64_t sys_yield(void) {
  return (int64_t)sys_call(SYS_YIELD, 0, 0, 0, 0);
}

static inline int64_t sys_fs_create(const char *path, uint64_t is_dir) {
  return (int64_t)sys_call(SYS_FS_CREATE, (uint64_t)path, is_dir, 0, 0);
}

static inline int64_t sys_fs_write(const char *path, const void *buf,
                                   uint64_t len, uint64_t offset) {
  return (int64_t)sys_call(SYS_FS_WRITE, (uint64_t)path, (uint64_t)buf,
                           len, offset);
}

static inline int64_t sys_fs_read(const char *path, void *buf, uint64_t len,
                                  uint64_t offset) {
  return (int64_t)sys_call(SYS_FS_READ, (uint64_t)path, (uint64_t)buf,
                           len, offset);
}

static inline int64_t sys_fs_list(const char *path, char *buf, uint64_t len) {
  return (int64_t)sys_call(SYS_FS_LIST, (uint64_t)path, (uint64_t)buf, len, 0);
}

static inline int64_t sys_map_mmio(uint64_t virt, uint64_t phys, uint64_t pages) {
  return (int64_t)sys_call(SYS_MAP_MMIO, virt, phys, pages, 0);
}

static inline uint32_t sys_pci_conf_read32(uint64_t bus, uint64_t dev,
                                           uint64_t func, uint64_t offset) {
  return (uint32_t)sys_call(SYS_PCI_CONF_READ32, bus, dev, func, offset);
}

static inline int64_t sys_exec(const char *path) {
  return (int64_t)sys_call(SYS_EXEC, (uint64_t)path, 0, 0, 0);
}

static inline int64_t sys_ipc_send(uint64_t target, const void *msg, uint64_t len) {
  return (int64_t)sys_call(SYS_IPC_SEND, target, (uint64_t)msg, len, 0);
}

static inline uint64_t sys_get_self_tid(void) {
  return (uint64_t)sys_call(SYS_GET_SELF_TID, 0, 0, 0, 0);
}

static inline int64_t sys_ipc_poll(void *buf, uint64_t capacity, uint64_t *sender_out) {
  return (int64_t)sys_call(SYS_IPC_POLL, (uint64_t)buf, capacity, (uint64_t)sender_out, 0);
}

static inline uint64_t sys_dma_alloc_page(uint64_t *phys) {
  return (uint64_t)sys_call(SYS_DMA_ALLOC_PAGE, (uint64_t)phys, 0, 0, 0);
}

static inline uint64_t sys_dma_free_page(void* page) {
  return (uint64_t)sys_call(SYS_DMA_FREE_PAGE, (uint64_t)page, 0, 0, 0);
}

static inline size_t ustrlen(const char *s) {
  size_t n = 0;

  while (s[n]) n++;

  return n;
}

static inline int ustrcmp(const char *a, const char *b) {
  while (*a && *a == *b) {
    a++;
    b++;
  }

  return (int)(unsigned char)*a - (int)(unsigned char)*b;
}

static inline int ustrncmp(const char *a, const char *b, size_t n) {
  for (size_t i = 0; i < n; i++) {
    unsigned char ca = (unsigned char)a[i];
    unsigned char cb = (unsigned char)b[i];

    if (ca != cb) return (int)ca - (int)cb;
    if (!ca) return 0;
  }

  return 0;
}

static inline void *umemcpy(void *dst, const void *src, size_t n) {
  uint8_t *d = dst;
  const uint8_t *s = src;

  for (size_t i = 0; i < n; i++) d[i] = s[i];

  return dst;
}

static inline void *umemset(void *dst, uint8_t v, size_t n) {
  uint8_t *d = dst;

  for (size_t i = 0; i < n; i++) d[i] = v;

  return d;
}

void* memset(void* dst, int v, size_t n) {
  umemset(dst, v, n);
  return dst;
}

void* memcpy(void* dst, const void* src, size_t n) {
  umemcpy(dst, src, n);
  return dst;
}

static inline size_t uitoa(int64_t val, char *buf, size_t cap) {
  if (cap == 0) return 0;

  size_t pos = 0;
  bool neg = val < 0;
  uint64_t u = neg ? (uint64_t)(-(val + 1)) + 1ULL : (uint64_t)val;

  char tmp[20];
  size_t tlen = 0;

  do {
    tmp[tlen++] = (char)('0' + u % 10);
    u /= 10;
  } while (u && tlen < sizeof(tmp));

  if (neg && pos + 1 < cap) buf[pos++] = '-';

  while (tlen && pos + 1 < cap) buf[pos++] = tmp[--tlen];

  buf[pos] = '\0';

  return pos;
}

typedef struct block_t {
  uint64_t size;
  bool is_used;
  struct block_t* next;
} block_t;

__attribute__((weak)) block_t* CURRENT_BLOCK;

static inline bool malloc_init() {
  void* page = (void*)sys_call(SYS_ALLOC_PAGE, 0, 0, 0, 0);
  if (!page) return false;

  CURRENT_BLOCK = (block_t*)page;
  
  *CURRENT_BLOCK = (block_t){
    .size = 4096 - sizeof(block_t),
    .is_used = false,
    .next = NULL
  };

  return true;
}

static inline void* malloc(uint64_t size) {
  if (size == 0 || size >= (4096 - sizeof(block_t))) {
    return NULL;
  }

  uint64_t aligned_size = (size + 15) & ~15ULL;
  
  for (block_t *block = CURRENT_BLOCK; block; block = block->next) {
    if (!block->is_used) {
      if (block->size < aligned_size) {
        void* page = (void*)sys_call(SYS_ALLOC_PAGE, 0, 0, 0, 0);

        if (!page) {
          return NULL;
        }
        
        block_t *new_block = (block_t*)page;
        
        *new_block = (block_t){
          .size = 4096 - sizeof(block_t),
          .is_used = true,
          .next = block->next
        };

        block->next = new_block;
        return (void*)((uint8_t*)new_block + sizeof(block_t));
      }

      if (block->size < aligned_size + sizeof(block_t) + 16) {
        block->is_used = true;
        return (void*)((uint8_t*)block + sizeof(block_t));
      }
      
      block_t* new_block = (block_t*)((uint8_t*)block + aligned_size + sizeof(block_t));

      *new_block = (block_t){
        .size = block->size - sizeof(block_t) - aligned_size,
        .is_used = false,
        .next = block->next
      };

      block->size = aligned_size;
      block->next = new_block;
      block->is_used = true;

      return (void*)((uint8_t*)block + sizeof(block_t));
    }
  }

  return NULL;
}

static inline void free(void *ptr) {
  if (!ptr) return;

  block_t* block = (block_t*)((uint8_t*)ptr - sizeof(block_t));
  block->is_used = false;
}

static inline void* realloc(void* ptr, uint64_t new_size) {
  if (!ptr) {
    return malloc(new_size);
  }

  if (new_size == 0) {
    free(ptr);
    return NULL;
  }

  if (new_size >= (4096 - sizeof(block_t))) {
    return NULL;
  }

  block_t* old_block = (block_t*)((uint8_t*)ptr - sizeof(block_t));
  uint64_t old_size = old_block->size;

  uint64_t aligned_new = (new_size + 15) & ~15ULL;

  if (aligned_new <= old_size) {
    return ptr;
  }

  void* new_ptr = malloc(new_size);

  if (!new_ptr) {
    return NULL;
  }

  umemcpy(new_ptr, ptr, old_size);
  free(ptr);

  return new_ptr;
}

static inline void uprintf(const char *fmt, ...) {
  va_list args;
  va_start(args, fmt);
  
  char c;

  while (c = *fmt++) {
    if (c == '%') {
      c = *fmt++;

      switch (c) {
        case 'd': {
          char buf[24];
          uint64_t len = uitoa(va_arg(args, int64_t), buf, 24);

          sys_write(1, buf, len);

          break;
        }

        case 'c': {
          char c = va_arg(args, char);

          sys_write(1, &c, 1);

          break;
        }

        case 's': {
          char *s = va_arg(args, char*);

          uint64_t len = ustrlen(s);
          sys_write(1, s, len);

          break;
        }
      }

      continue;
    }

    sys_write(1, &c, 1);
  }

  va_end(args);
}

static inline int64_t uipc_request(uint64_t target, const void *query, uint64_t query_len, void *response, uint64_t response_size, uint64_t* sender_out) {
  sys_ipc_send(target, query, query_len);

  while (true) {
    int64_t read = sys_ipc_poll(response, response_size, sender_out);

    if (read >= response_size) {
      return read;
    }
  }
}

#endif // NYV_SYSLIB_H
