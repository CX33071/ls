```c
//目录操作相关：dirent.h
//命令行参数解析相关：getopt.h
//组信息查询头文件：grp.h
//系统限制常量头文件：limiti.h
//本地化设置头文件：locale.h
//用户信息查询头文件:pwd.h
//标准输入输出头文件：stdio.h
//标准库头文件：stdlib.h
//字符串处理头文件：string.h
//系统调用头文件：unistd.h
//时间处理头文件：time.h
//文件属性/权限核心头文件：sys/stat.h
//系统类型定义头文件：sys/types.h
#include <dirent.h>//提供目录打开、读取、关闭及目录项结构体的定义struct dirent(存储目录项信息如目录名d_name,inode号，通过struct dirent获取每个文件的名称)scandir(用来获取目录下所有文件，直接返回排序后的目录项数组，4个参数：要读取的目录路径，存储读取的文件的数组，过滤函数，排序函数)
#include <getopt.h>//解析命令行中的短选项，getopt()循环解析短选项，返回当前解析到的选项字符，optopt存储无效选项，3个参数：int argc命令行参数的个数。char*argv[]字符串数组（命令行参数列表），存储用户输入的选项和参数，getopt会遍历argv中的选项（以-开头的参数），自动跳过非选项参数（目录路径）。char*optstring：选项字符串，每个字符代表一个支持的选项
#include <grp.h>//提供组ID到组名的映射功能，用于ls-l显示文件所属组，struct group:存储组信息（如用户名gr_name,组ID gr_gid),getgrgid(gid_t_gid)根据组ID获取对应的组信息结构体，代码中用它将st_gid文件的组ID转换为可读的组名（如root）
#include <limits.h>//定义系统级限制的常量（ 如路径最大长度、文件名最大长度），避免硬编码错误提供PATH_MAX系统支持的最大路径长度，确保路径缓冲区大小符合系统限制，避免因路径过长导致的内存溢出
#include <locale.h>//设置程序的本地化规则（如字符编码、排序规则），支持中文等非ASCII字符的正确排序和显示。setlocale()设置指定类别的本地化规则，如setlocale(LC_COLLATE,"")设置排序规则为系统默认（支持中文按拼音排序），setlocale(LC_CTYPE,"")设置字符类型处理规则（支持中文等多字节字符）。strcoll依赖LC_COLLATE用于按本地化规则比较字符串（代码中中文文件名排序用它）
#include <pwd.h>//提供用户ID到用户名的映射功能，用于ls-l显示文件所有者，struct passwd：存储用户信息（如用户名pw_name、用户IDpw_uid),getpwuid(st_uid)根据用户ID获取对应的用户信息结构体，代码中用它将st_uid转为可读的用户名（root)
#include <stdio.h>//标准输入输出头文件printf,snprintf,fprintf(输出错误信息到标准错误流)
#include <stdlib.h>//malloc,free,qsort,atoi(const char*nptr)字符串转整数，代码中用于数字文件名的排序,提取连续的数字字符并转换为对应的整数，遇到非数字字符则停止转换。strdup复制字符串（分配堆内存），代码中用于存储递归遍历的子目录路径,用于动态复制字符串——自动分配足够的内存，包括结束符\0，并将原字符串的内容拷贝到新内存中，最终返回指向新字符串的指针
#include <string.h>//strcmp,strlen,strchr(查找字符在字符串最后一次出现的位置)
#include <sys/stat.h>//定义文件状态结构体、文件类型/权限常量，提供获取文件属性的函数。struct stat:存储文件的详细属性（权限st_mode、大小st_size、修改时间st_mtime、硬链接数st_nlink、uid/gid。lstat()获取文件状态，代码中用它获取每个文件的权限、大小等信息，与stat的区别：不跟随符号链接，跳过符号链接，直接获取符号链接的属性。文件类型常量：S_ISDIR（目录） S_ISLNK（符号链接） S_ISCHR（字符设备）代码中用于判断文件类型。权限常量：S_IRUSR（所有者读）S_IWUSR（所有者写） S_IXUSR（所有者执行），代码中用于解析文件权限位rwxrwxrwx。特殊权限常量：S_ISUID（Set UID) S_ISGID(Set GID),代码中用于处理特殊权限显示 
#include <sys/types.h>//定义系统级数据类型：uid_t,gid_t(用户ID/组ID的类型）,mode_t（文件权限/文件类型的类型）,ino_t（inode号的类型），若缺少,struct stat中的类型会未定义，编译直接报错
#include <time.h>//提供时间戳转换、格式化功能，用于ls-l显示文件修改时间。struct tm:存储分解后的时间，localtime(time_t *timep):将time_t类型的时间戳转换为本地时间的struct tm结构体，strftime:将struct tm格式化为人类可读的字符串，如%m %d %H %M
#include <unistd.h>//提供POSIX标准的系统调用（如readlink(char*path,char*buf,size_t bufsiz)读取符号链接的目标路径,getpid),及STDIN_FILENO等常量的定义
//头文件依赖关系：dirent.h（遍历目录）->sys/stat.h（获取文件属性）->pwd.h/grp.h（解析用户/组名）->time.h（处理修改时间）->stdio.h（输出结果）
//辅助依赖:getopt.h（解析参数）->stdlib.h（排序/内存分配）->string.h（字符串处理）->locale.h（本地化支持）->limits.h（？系统限制）
//ANSI转义序列基础格式：、033：ASCII码中的ESC字符，是ANSI转义序列的起始标记，告诉终端接下来是控制指令，不是普通文本，【：转义序列的分隔符，紧跟控制参数，m:转义序列的结束标记，告诉终端后续为普通文本
#define BLUE "\033[1;34m"//目录文件
#define GREEN "\033[1;32m"//可执行文件
#define YELLOW "\033[1;33m"//字符设备文件&块设备文件
#define CYAN "\033[1;36m"//符号链接文件（软链接）
#define MAGENTA "\033[1;35m"//图片文件
#define RESET "\033[0m"//重置文本样式，恢复终端默认文本样式
#define RED "\033[1;31m"//压缩文件/有特殊权限但无执行权限的文件（避免用户误操作无执行权限的SetUID文件
#define PATH_MAX 4096//不同系统有不同值，更具兼容性
#define BLOCK_SIZE 512
char* dir1;//存储当前正在遍历的目录路径，供compare_time函数拼接文件的全路径，要获取文件的修改时间，必须通过lstat函数，但lstat需要传入文件的全路径，compare回调函数的参数只能是const void*（指向要比较的两个元素），无法额外传递参数，所以compare_time要想拿到dir1不能通过函数参数，只能通过全局变量。也可以不使用全局函数，在list_dir中定义static char*dir1;dir1=dir;
int flag_a = 0;
int flag_R = 0;
int flag_r = 0;
int flag_t = 0;
int flag_i = 0;
int flag_s = 0;
int flag_l = 0;
void init_locale() {//初始化程序德本地化规则，Locale告诉程序按哪个地区的副ize处理数据，C语言默认的Locale是C（仅支持ASCII，无法正确识别多字节字符），所以必须手动设置Locale为系统默认的本地化规则setlocale(int category,const char*locale)
    setlocale(LC_COLLATE, "");//LC_COLLATE字符串排序规则类别：控制strcoll函数行为，决定文件名的排序方式（中文按拼音排序）LC——CTYPE：字符类型处理类别：控制字符编码识别、字符分类（正确识别多字节字符）
    //setlocale的locale参数有三种取值：“”：使用系统环境变量中配置的默认Locale，通常是用户登陆时设置的zh_CN.UTF-8(中文系统）,NULL:查询当前Locale,不修改。具体Locale名：强制设置为指定的Locale
    setlocale(LC_CTYPE, "");
}
//LC_COLLATE控制strcoll函数，设置字符串排序规则，LC_CTYPE控制字符编码识别如UTF-8中文
int houzhui(char*filename,char*arr[],int count){//判断一个文件名的后缀是否为指定后缀，且匹配时忽略大小写，满足后缀列表返回1,不满足返回0，count是后缀列表个数
    char* houzhui = strrchr(filename, '.');//返回.在filename中最后出现的位置索引，没找到返回NULL
    if(!houzhui){
        return 0;
    }
    houzhui++;//跳过.指针指向后缀
    for (int i = 0; i < count;i++){
        if(strcasecmp(houzhui,arr[i])==0){
            return 1;
        }
    }
    return 0;
}
int type(char c,int is_chinese_char) {//数字>中文>符号>英文，根据字符类型返回优先级编号，被youxianji调用，为文件名排序提供类型优先级依据
    if(is_chinese_char){//youxianji中传入的中文标志位
        return 2;
    }else if(c>='0'&&c<='9'){
        return 3;
    }else if((c>='a'&&c<='z')||(c>='A'&&c<='Z')){
        return 0;
    }else{
        return 1;
    }
}
int youxianji(char* str) {//文件名优先级判断函数
    char* ptr = str;
    while (*ptr == '.') {//处理隐藏文件，跳过.
        ptr++;
        if (*ptr == '\0') {//若文件名仅为.也要返回值，保证逻辑闭环，返回什么值都行
            return -1;
        }
    }
    unsigned char first_byte = (unsigned char)*ptr;//取首字符的无符号值，避免负数值判断错误，char:-128-127,UTF-8编码的中文字符占3字节，其首字节的取值范围是0xE0-0xEF,十进制224-239
    if (first_byte >= 0xE0 && first_byte <= 0xEF) {//是否为UTF-8中文首字节，UTF-8中文占3字节
        return type(first_byte, 1);  //是中文返回中文优先级
    } else {
        return type(first_byte, 0); //不是中文返回其他
    }
}
int is_chinese(char* str) {//判断.之前的部分是否全为中文字符
    char* start = strchr(str, '.');
    int len;
    if (start == NULL) {
        len = strlen(str);
    } else {
        len = start - str;//如果中文后面有后缀的话有效下标为后缀前最后一个下标
    }
    char* ptr = str;
    int i = 0;
    while (i < len) {
        unsigned char c = (unsigned char)ptr[i];
        if (!(c >= 0xE0 && c <= 0xEF)) {
            return 0;
        }
        i += 3;//中文一般3个字节，跳过后续2字节，直接判断下一个字符的首字节
    }
    return 1;
}
int is_english(char* str) {
    if(*str=='.'){
        str++;
    }
    while (*str != '\0') {//跳过.，验证剩余是否为英文字母或.
        unsigned char c = (unsigned char)*str;
        if (!((c >= 0x41 && c <= 0x5A) || (c >= 0x61 && c <= 0x7A)||(c=='.'))) {
            return 0;
        }
        str++;
    }
    return 1;//全部符合才返回1
}

int compare_name(const void* a, const void* b) {//按文件名类型优先级+名称排序
    struct dirent** e1 = (struct dirent**)a;//待比较元素的地址，在直接对void*解引用会出错，必须先进行强制类型转换
    struct dirent** e2 = (struct dirent**)b;
    if (strcmp((*e1)->d_name, ".") == 0)//.和..置顶
        return -1;
    if (strcmp((*e2)->d_name, ".") == 0)
        return 1;
    if (strcmp((*e1)->d_name, "..") == 0)
        return -1;
    if (strcmp((*e2)->d_name, "..") == 0)
        return 1;
    int d1 = youxianji((*e1)->d_name);//调用youxianji获取两个文件名的优先级编号
    int d2 = youxianji((*e2)->d_name);
    if(d1!=d2){//优先级不同按优先级排序，相同按类型内分别排序，数字用atoi转整数比较（123<45按数值比较，而非字符串），中文用strcoll按本地化规则排序，字符用strcmp,英文跳过.后用strcasecmp忽略大小排序
        return flag_r ? (d1 - d2) : (d2 - d1);
    }
    int num = 0;
    switch(d1){
        case 3:
            num = atoi((*e1)->d_name) - atoi((*e2)->d_name);
            break;
        case 2:
            num = strcoll((*e1)->d_name, (*e2)->d_name);
            break;
        case 1:
            num = strcmp((*e1)->d_name, (*e2)->d_name);
            break;
        case 0:
            char* cmp1 = (*e1)->d_name;
            while (*cmp1 == '.')//跳过.进行比较,类似.git之类，避免排在所有文件最前面
                cmp1++;
            char* cmp2 = (*e2)->d_name;
            while (*cmp2 == '.')
                cmp2++;
            num = strcasecmp(cmp1, cmp2);
            break;
        default:
            num = strcmp((*e1)->d_name, (*e2)->d_name);
    }
    return flag_r ? -num : num;
}
int compare_time(const void* a, const void* b) {//按文件修改时间排序，新文件在前
    //细节：全局变量dir1，qsort回调函数无法传递额外参数，用lstat避免跟随符号链接，只获取链接本身修改时间，不跟随，st_mtime是Unix时间戳（秒数）
    struct dirent** e1 = (struct dirent**)a;
    struct dirent** e2 = (struct dirent**)b;
    char path1[PATH_MAX];//用于存放完整路径
    char path2[PATH_MAX];
    if (dir1[strlen(dir1) - 1] == '/') {//避免输入非项目参数后带/后续拼接错误
        snprintf(path1, PATH_MAX, "%s%s", dir1, (*e1)->d_name);//用dir1全局变量（当前遍历目录）+文件名
        snprintf(path2, PATH_MAX, "%s%s", dir1, (*e2)->d_name);
    } else {
        snprintf(path1, PATH_MAX, "%s/%s", dir1, (*e1)->d_name);
        snprintf(path2, PATH_MAX, "%s/%s", dir1, (*e2)->d_name);
    }
    struct stat st1;
    struct stat st2;
    if (lstat(path1, &st1) == -1 || lstat(path2, &st2) == -1) {//获取两个文件的状态，包含修改时间st_mtime(时间戳)
        return 0;
    }
    long num = st2.st_mtime - st1.st_mtime;//新文件时间戳更大排在前面
    return flag_r ? -num : num;
}
int filter(const struct dirent* entry) {//scandir的过滤回调函数，控制是否显示隐藏文件
    return flag_a ? 1 : (entry->d_name[0] != '.');
}
void print_file(char* full_path, struct dirent* entry, struct stat* st) {//文件详情显示函数，支持：标志位：-i,-s,-l彩色显示：按文件类型/后缀着色，特殊文件：符号链接显示目标路径（文件全路径、目录项结构体包含文件名、文件状态结构体包含权限、大小、修改时间）
    if (flag_i) {//显示inode号
        printf("%8ld ", (long)st->st_ino);
    }
    if (flag_s) {//文件大小，st->st_bllocks是文件占用的磁盘块数，每块BLOCK——SIZE=512,转换为KB显示512字节*块数/1024,占5字符宽度
        printf("%5ld ", (long)(st->st_blocks * BLOCK_SIZE / 1024));//换单位
    }
    if (flag_l) {//文件类型、文件权限rwxrwxrwx、硬链接数、所有者名称(无则显示UID）、所属组名称（无则显示GID）、文件大小、修改时间
        if (S_ISDIR(st->st_mode)) {
            printf("d");
        } else if (S_ISLNK(st->st_mode)) {
            printf("l");
        } else if (S_ISCHR(st->st_mode)) {
            printf("c");
        } else if (S_ISBLK(st->st_mode)) {
            printf("b");
        } else if (S_ISFIFO(st->st_mode)) {
            printf("p");
        } else if (S_ISSOCK(st->st_mode)) {
            printf("s");
        } else {
            printf("-");
        }
        printf((st->st_mode & S_IRUSR) ? "r" : "-");
        printf((st->st_mode & S_IWUSR) ? "w" : "-");
        if (st->st_mode & S_ISUID) {
            printf((st->st_mode & S_IXUSR) ? "s" : "S");
        } else {
            printf((st->st_mode & S_IXUSR) ? "x" : "-");
        }
        printf((st->st_mode & S_IRGRP) ? "r" : "-");
        printf((st->st_mode & S_IWGRP) ? "w" : "-");
        if (st->st_mode & S_ISGID) {
            printf((st->st_mode & S_IXGRP) ? "s" : "S");
        } else {
            printf((st->st_mode & S_IXGRP) ? "x" : "-");
        }
        printf((st->st_mode & S_IROTH) ? "r" : "-");
        printf((st->st_mode & S_IWOTH) ? "w" : "-");
        printf((st->st_mode & S_IXOTH) ? "x" : "-");
        printf("    %3ld    ", (long)st->st_nlink);
        struct passwd* pw = getpwuid(st->st_uid);//将用户ID转化为可读用户名
        char uid_buf[100];
        snprintf(uid_buf, sizeof(uid_buf), "%d", st->st_uid);  
        printf("%-8s    ",
               pw ? pw->pw_name : uid_buf); //所有者名称用getpwuid获取，失败时显示数字UID，兼容无用户名的场景
        struct group* gr = getgrgid(st->st_gid);
        char gid_buf[100];
        snprintf(gid_buf, sizeof(gid_buf), "%d", st->st_gid);
        printf("%8s ", gr ? gr->gr_name : gid_buf);
        printf("%8ld ", (long)st->st_size);
        struct tm* tm = localtime(&st->st_mtime);
        char time_str[32];
        strftime(time_str, sizeof(time_str), "%m月 %d %H:%M", tm);
        printf("%s ", time_str);
    }
    if (S_ISDIR(st->st_mode)) {//目录->蓝色
        printf(BLUE); 
    } else if (S_ISLNK(st->st_mode)) {//链接->青色
        printf(CYAN);  
    } else if (S_ISCHR(st->st_mode) || S_ISBLK(st->st_mode)) {//设备文件->黄色
        printf(YELLOW);
    } else if (S_ISFIFO(st->st_mode)) {
        printf(YELLOW); 
    } else if (S_ISSOCK(st->st_mode)) {
        printf(MAGENTA); 
    } else {//普通文件按后缀/权限着色
        char* filename = entry->d_name;
        char* arr1[] = {"gz", "xz", "zip"};
        char* arr2[] = {"jpg", "png"};
        if(houzhui(filename,arr1,sizeof(arr1)/sizeof(arr1[0]))){//压缩文件->红色
            printf(RED);
        }else if(houzhui(filename,arr2,sizeof(arr2)/sizeof(arr2[0]))){//图片->紫色
            printf(MAGENTA);
        } else if ((st->st_mode & (S_ISUID | S_ISGID)) &&!(st->st_mode &(S_IXUSR | S_IXGRP | S_IXOTH))) {//特殊权限无执行
            printf(RED);
        }else if(st->st_mode & (S_IXUSR | S_IXGRP | S_IXOTH)){//有执行权限，可执行文件->绿色
            printf(GREEN);
        }
    }
    if (flag_l && S_ISLNK(st->st_mode)) {//长格式下的符号链接显示目标路径
        char link_path[PATH_MAX];
        ssize_t len = readlink(full_path, link_path, PATH_MAX - 1);//readlink获取目标路径，lstat确保获取链接本身属性而非目标文件
        if (len != -1) {
            link_path[len] = '\0';
            printf("%s->%s\n", entry->d_name, link_path);
        } else {
            printf("%s\n", entry->d_name);
        }
    } else {//普通文件直接显示文件名
        printf("%s\n", entry->d_name);
    }
    printf(RESET);
}
void list_dir(char* dir) {//目录遍历核心函数，，遍历指定目录，排序目录项，显示文件详情，支持-R递归遍历子目录，参数为待遍历的目录路径
    if (flag_R) {//递归模式显示目录名
        printf("%s:\n", dir);
    }
    struct dirent** entries;//目录项数组
    dir1 = dir;//为compare_time赋值当前目录
    int count = scandir(dir, &entries, filter, NULL);//目录项数量，NULL默认排
    if (count == -1) {
        perror("scandir failed");
        return;
    }
    if (flag_t) {
        qsort(entries, count, sizeof(struct dirent*), compare_time);
    } else {
        qsort(entries, count, sizeof(struct dirent*), compare_name);
    }
    char** arrs = (char**)malloc(count * sizeof(char*));//存储子目录路径
    int arrs_count = 0;//子目录个数
    for (int i = 0; i < count; i++) {
        struct dirent* entry = entries[i];
        char full_path[PATH_MAX];
        if (dir[strlen(dir) - 1] == '/') {//防止拼接路径错误，有的路径后带/，拼接后出现//
            snprintf(full_path, PATH_MAX, "%s%s", dir, entry->d_name);
        } else {
            snprintf(full_path, PATH_MAX, "%s/%s", dir, entry->d_name);
        }
        struct stat st;
        if (lstat(full_path, &st) == 0) {
            print_file(full_path, entry, &st);//显示文件详情
            if (flag_R && !S_ISLNK(st.st_mode) && S_ISDIR(st.st_mode) &&
                strcmp(entry->d_name, ".") != 0 &&
                strcmp(entry->d_name, "..") != 0) {//跳过.和..还有软链接，判断是否为目录且在递归模式下，跳过.和..避免无限递归，排除符号链接避免跟随链接导致循环
                char* path1 = strdup(full_path);//复制目录路径并为其分配内存（在堆上），分配失败返回NULL，避免后续覆盖
                if (path1 != NULL) {
                    arrs[arrs_count++] = path1;
                } else {
                    perror("strdup failed");
                }
            }
        } else {
            printf("%s\n", entry->d_name);//获取状态失败，直接显示文件名
        }
        free(entries[i]);//释放目录项内存
    }
    free(entries);//释放目录项数组
    if (!flag_l) {//print_file中-l自动换行，非-l需手动换行（每个文件后需换行）
        printf("\n");
    }
    for (int i = 0; i < arrs_count; i++) {//重复依次递归子目录
        list_dir(arrs[i]);
        free(arrs[i]);//释放strdup分配的内存
    }
    free(arrs);
}
//初始化本地设置->解析命令行选项->收集要操作的路径（目录/文件）->遍历路径：若路径是目录->调用list_dir遍历并显示目录内容;若路径是普通文件->直接调用print_file显示文件详情
int main(int argc, char* argv[]) {
    init_locale();//调用，设置程序的本地化规则（支持中文等非ASCII字符的正确排序），程序启动时初始化
    int num;
    while ((num = getopt(argc, argv, "laRtris")) != -1) {//第三个参数无冒号表示无参数，如-l不需要额外参数，getopt循环解析每个选项，解析完返回-1,遇到未定义的选项，getopt会返回？，optopt存储无效选项字符
        switch (num) {
            case 'a'://显示隐藏文件
                flag_a = 1;
                break;
            case 'l'://长格式显示，7个字段：权限、链接数、所有者、所属组、文件大小、修改时间、文件名/目录名
                //第1个字符：文件类型：-普通文件d目录l符号链接c字符设备文件b块设备文件s套解字文件p管道文件
                //第2-4字符：所有者权限
                //5-7：所属组权限
                //8-10：其他用户权限
                //链接数：普通文件：表示文件的硬链接数，目录：表示该目录下的子目录数量
                //文件大小：默认以字节为单位显示大小
                flag_l = 1;
                break;
            case 'R'://递归遍历子目录
                flag_R = 1;
                break;
            case 's'://显示文件大小（以KB为单位）
                flag_s = 1;
                break;
            case 'i'://显示inode号
                flag_i = 1;
                break;
            case 't'://按修改时间排序（新文件在前）
                flag_t = 1;
                break;
            case 'r'://反向排序（默认升序->降序）
                flag_r = 1;
                break;
            case '?':
                fprintf(stderr, "ls:参数无效：‘%c'\n", optopt);
        }
    }
    int dir_count = 0;
    char* dirs[PATH_MAX];//存储要操作的路径（目录或文件）
    for (int i = optind; i < argc; i++) {//getopt解析完后optind指向第一个非选项参数的索引，将所有路径参数存入dirs数组
        dirs[dir_count++] = argv[i];
    }
    if (dir_count == 0) {//无路径参数时，默认操作当前目录
        dirs[dir_count++] = ".";
    }
    for (int i = 0; i < dir_count; i++) {
        struct stat st;//存储文件的详细属性（权限、类型、大小等）
        if (stat(dirs[i], &st) == -1) {//获取路径的文件属性，存入st结构体，若失败返回-1
            perror(dirs[i]);
            continue;
        }
        if (S_ISDIR(st.st_mode)) {//判断st.st_mode（文件类型+权限）是否为目录，如果时目录：遍历目录内容并显示
            list_dir(dirs[i]);
        } else {//普通文件直接显示文件详情
            struct dirent entry = {0};//print_file的参数要求是struct dirent*entry（目录项结构体），但普通文件不是目录项，因此需要手动构造一个dirent结构体，仅赋值d_name。初始化结构体，避免垃圾值
            snprintf(entry.d_name, sizeof(entry.d_name) - 1, "%s", dirs[i]);//将普通文件的路径存入entry.d_name
            entry.d_name[sizeof(entry.d_name) - 1] = '\0';
            print_file(dirs[i], &entry, &st);//传入文件全路径、构造的dirent结构体、stat获取的st结构体
            if (!flag_l) {//（每个文件一行）长格式下，print_file会自动换行不用换行，不是长格式print_file不换行需要手动换行
                printf("\n");
            }
        }
    }
    return 0;
}
//目录项数组是一个目录下所有文件/子目录的定位关键信息集合，数组中每个元素都是一个目录项，对应目录下的一个文件/子目录
```

