**`#include <dirent.h>`**

`<dirent.h>` 是 Unix/Linux 系统中用于目录操作的核心头文件，提供了一系列函数和数据结构，用于打开、读取、关闭目录，以及获取目录项（文件 / 子目录）的信息。**实现ls的重要头文件**

`DIR 结构体`

目录流的抽象表示，类似于文件操作中的 `FILE*`。由 `opendir()` 函数返回，用于后续的目录读取操作（如 `readdir()`、`rewinddir()` 等）。

其内部结构由系统实现定义，用户无需直接操作成员，仅通过函数接口使用。

`struct diret结构体`

存储单个目录项的重要信息,结构体主要成员：

```c
struct dirent {
    ino_t          d_ino;       // inode 编号（文件的唯一标识）
    off_t          d_off;       // 目录中的偏移量（用于定位目录项）
    unsigned short d_reclen;    // 本结构体的长度（包含变长字段）
    unsigned char  d_type;      // 文件类型（如 DT_REG 普通文件、DT_DIR 目录等），可避免额外调用stat()
    char           d_name[256]; // 文件名（以 null 结尾的字符串）
};

```

`opendir()`打开目录

```c
DIR *opendir(const char *name);
```

打开路径 `name` 对应的目录，返回目录流指针 `DIR*`

返回值：成功返回非空指针；失败返回 `NULL`

`readdir()`读取目录项

```c
struct dirent *readdir(DIR *dirp);

```

从目录流 `dirp` 中读取下一个目录项，返回 `struct dirent*`

返回值：成功返回目录项指针；读取到末尾或失败返回 `NULL`

`closedir()`关闭目录流

```c
int closedir(DIR *dirp);

```

关闭目录流 `dirp`，释放相关资源。

返回值：成功返回 `0`；失败返回 `-1` 并设置 `errno`

`rewinddir()`重置目录流指针

头文件：`#include <dirent.h>`

​	       `#include <sys/types.h>`

```c
void rewinddir(DIR *dirp);

```

将目录流 `dirp` 的读取指针重置到目录起始位置，方便重新遍历

**`snprintf(full_path, sizeof(full_path), "%s/%s", dir_path, entry->d_name);`**

作用：拼接目录路径和文件名，生成文件的完整路径

`full_path`：目标字符数组，存储拼接后的完整路径

`sizeof(full_path)`：限制写入 `full_path` 的最大字节数（包括终止符 `\0`）

`"%s/%s"`：格式化字符串

`dir_path`：当前目录的路径

`entry->d_name`：目录项中的文件名或子目录名

**为什么用`snprintf`不用`strcat`**

限制了`sizeof`避免溢出，`strcat`要先复制`target_dir`，再拼接

**`if (stat(full_path, &stat_buf) == 0 && S_ISDIR(stat_buf.st_mode))`**

作用：判断拼接后的完整路径是否为一个有效目录

`strdup`

`if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)`

