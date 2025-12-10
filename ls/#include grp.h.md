`#include <grp.h>`

处理用户组信息的头文件

结构体

`struct group` 结构体，用于存储用户组的详细信息

```c
struct group {
    char   *gr_name;   // 组名（如 "root"、"staff"、"users"）
    char   *gr_passwd; // 组密码（通常为 "x"，表示密码存储在 /etc/gshadow 中）
    gid_t   gr_gid;    // 组 ID（数值型，如 root 组为 0）
    char  **gr_mem;    // 指向组内用户列表的指针数组（以 NULL 结尾）
};
```

函数（用于查询用户组信息）

1. **`getgrgid()`**

根据组 ID（`gid_t`）获取组信息

2. **`getgrnam()`**

根据组名（字符串）获取组信息