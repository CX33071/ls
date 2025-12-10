`#include  <pwd.h>`

结构体

`<pwd.h>` 中最关键的是 `struct passwd` 结构体，用于存储用户账户的详细信息

```c
struct passwd {
    char   *pw_name;   // 用户名（如 "root"、"user1"）
    char   *pw_passwd; // 加密后的密码（现代系统中通常为 "x"，表示密码存储在 /etc/shadow 中）
    uid_t   pw_uid;    // 用户 ID（数值型，如 root 为 0）
    gid_t   pw_gid;    // 主组 ID（数值型）
    char   *pw_gecos;  // 用户全名或注释信息（如 "System Administrator"）
    char   *pw_dir;    // 家目录路径（如 "/root"、"/home/user1"）
    char   *pw_shell;  // 默认 shell 路径（如 "/bin/bash"、"/bin/zsh"）
};
```

函数

1. `getpwuid()`

根据用户 ID（`uid_t`）获取用户信息

2. `getpwnam()`

根据用户名（字符串）获取用户信息