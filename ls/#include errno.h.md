`#include <errno.h>`

它定义了一个全局变量 `errno` 和一系列错误码宏，用于标识系统调用或库函数执行时发生的具体错误类型，当系统调用失败时，将全局变量errno设置为一个对应的错误码，通过错误码宏来判断错误原因

一、全局变量errno

二、错误码宏

| 错误码宏 | 含义说明                   | 常见场景举例                             |
| -------- | -------------------------- | ---------------------------------------- |
| `EACCES` | 权限不足                   | 尝试打开无权限的文件                     |
| `ENOENT` | 文件或目录不存在           | 打开不存在的路径 `open("nonexist", ...)` |
| `EEXIST` | 文件已存在                 | 用 `O_CREAT                              |
| `EBADF`  | 无效的文件描述符           | 对已关闭的文件描述符调用 `read()`        |
| `EIO`    | I/O 错误（硬件或底层错误） | 磁盘读写失败                             |
| `ENOMEM` | 内存不足                   | `malloc()` 分配内存失败                  |
| `ERANGE` | 数值超出范围               | `strtol()` 转换的数值过大                |
| `EINVAL` | 无效的参数                 | 向函数传递不合法的参数                   |

三、错误信息函数

strerror():<string.h>

```c
#include <string.h>
char*strerror(int errnum);
```

errnum通常是全局变量errno的值，也可以是错误码宏

返回值为指向错误原因字符串的指针

无输出位置，需手动打印

```c
 printf("错误（errno）：%s\n", strerror(errno));
```

perror():<stdio.h>

```c
#include <stdio.h>  
void perror(const char *s);
```

s字符串，相当于错误原因前的提示信息，perror会先输出s字符串，然后自动输出：再输出当前errno对应的错误描述，始终输出到标准错误流stedrr