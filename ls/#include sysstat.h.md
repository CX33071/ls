**`#include <sys/stat.h>`**

用于**获取和操作文件状态与属性**的核心头文件,用于`ls -l`、权限检查、文件类型判断

| 类别       | 关键元素                                                     |
| ---------- | ------------------------------------------------------------ |
| 核心结构体 | `struct stat`（存储文件属性：权限、大小、时间等）            |
| 文件类型宏 | `S_ISDIR()`（目录）、`S_ISREG()`（普通文件）、`S_ISLNK()`（符号链接）等 |
| 权限宏     | `S_IRUSR`（所有者读）、`S_IWGRP`（组写）、`S_IXOTH`（其他执行）等 |
| 核心函数   | `stat()`、`lstat()`、`fstat()`（获取文件属性）               |

一、核心结构体

```c
struct stat {
    ino_t    st_ino;     // 文件的 inode 编号（唯一标识）
    mode_t   st_mode;    // 文件类型 + 权限（最核心字段）
    nlink_t  st_nlink;   // 硬链接数量
    uid_t    st_uid;     // 所有者 UID（用户 ID）
    gid_t    st_gid;     // 所属组 GID（组 ID）
    off_t    st_size;    // 文件大小（字节，普通文件有效）
    time_t   st_mtime;   // 最后修改时间（时间戳）
    time_t   st_atime;   // 最后访问时间
    time_t   st_ctime;   // 元数据（权限等）最后变更时间
};

```

二、文件类型判断宏（基于 `st_mode`）

用于解析 `st_mode` 字段，判断文件类型（返回非 0 表示真）：

| 宏              | 含义                     | 对应 `ls -l` 前缀 |
| --------------- | ------------------------ | ----------------- |
| `S_ISDIR(mode)` | 是否为目录               | `d`               |
| `S_ISREG(mode)` | 是否为普通文件           | `-`               |
| `S_ISLNK(mode)` | 是否为符号链接           | `l`               |
| `S_ISCHR(mode)` | 是否为字符设备（如终端） | `c`               |
| `S_ISBLK(mode)` | 是否为块设备（如硬盘）   | `b`               |

**示例**：判断路径是否为目录

```c
struct stat buf;
if (stat("/home", &buf) == 0 && S_ISDIR(buf.st_mode)) {
    printf("是目录\n");
}

```

三、文件权限宏（基于 `st_mode`）

解析 `st_mode` 中的权限位（按 “所有者、组、其他” 三类用户划分）：

| 类别     | 读权限    | 写权限    | 执行权限  |
| -------- | --------- | --------- | --------- |
| 所有者   | `S_IRUSR` | `S_IWUSR` | `S_IXUSR` |
| 所属组   | `S_IRGRP` | `S_IWGRP` | `S_IXGRP` |
| 其他用户 | `S_IROTH` | `S_IWOTH` | `S_IXOTH` |

**示例**：判断文件是否对所有者可写

```c
if (buf.st_mode & S_IWUSR) {
    printf("所有者有写权限\n");
}

```

四、核心函数：获取文件属性

| 函数原型                                        | 功能描述                                                     |
| ----------------------------------------------- | ------------------------------------------------------------ |
| `int stat(const char *path, struct stat *buf)`  | 获取 `path` 指向的文件属性（若为符号链接，会跟随链接指向的目标）,buf用来存储获取的文件属性 |
| `int lstat(const char *path, struct stat *buf)` | 与 `stat` 类似，但**不跟随符号链接**（获取链接本身的属性）   |
| `int fstat(int fd, struct stat *buf)`           | 通过已打开文件的文件描述符 `fd` 获取属性                     |

**返回值**：成功返回 `0`，失败返回 `-1`（并设置 `errno` 提示错误原因）

**`strdup`**

