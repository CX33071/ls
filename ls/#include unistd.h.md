`#include <unistd.h>`

该头文件中包含的常见内容如下：

1. **进程控制函数**：
   - `fork()`：创建新进程
   - `execve()`：执行新程序（其他 `exec` 系列函数的基础）
   - `exit()`：终止进程
   - `getpid()`、`getppid()`：获取当前进程 ID 和父进程 ID
2. **文件操作相关**：
   - `read()`、`write()`：底层文件读写
   - `close()`：关闭文件描述符
   - `lseek()`：移动文件指针
   - `dup()`、`dup2()`：复制文件描述符
3. **系统信息与环境**：
   - `getcwd()`：获取当前工作目录
   - `chdir()`：改变当前工作目录
   - `getuid()`、`geteuid()`：获取用户 ID 和有效用户 ID
   - `getgid()`、`getegid()`：获取组 ID 和有效组 ID
4. **时间与睡眠**：
   - `sleep()`：让进程休眠指定秒数
   - `usleep()`：休眠指定微秒数（部分系统支持）
5. **其他工具函数**：
   - `pipe()`：创建管道
   - `access()`：检查文件访问权限
   - `alarm()`：设置闹钟信号

函数：

`getcwd()`获取当前工作目录到buf

`char*getcwd(char*buf,size_t size);`

- `buf`：指向一个字符数组的指针，用于存储当前工作目录的路径字符串。

- `size`：`buf` 缓冲区的大小

  **返回值**：

- 成功：返回 `buf`
- 失败：返回 `NULL`，并设置 `errno` 表示错误原因（如缓冲区大小不足、路径不存在等）

chdir	改变当前工作目录

int chdir(const char*path);

path为要切换到的目标目录

成功返回0,失败返回-1