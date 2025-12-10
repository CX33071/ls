#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <stdio.h>
#include <getopt.h>
#include <limits.h>
#include <unistd.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#define PATH_MAX 4096
int flag_a = 0;
int flag_l = 0;
int flag_R = 0;
int flag_r = 0;
int flag_t = 0;
int flag_s = 0;
int flag_i = 0;
char* dir1;
void init_locale() {
    setlocale(LC_COLLATE, "");
    setlocale(LC_CTYPE, "");
}
int houzhui(char*filename,char*arr[],int count){
    char* houzhui = strchr(filename, '.');
    if(!houzhui){
        return 0;
    }
    houzhui++;
    for (int i = 0; i < count;i++){
        if(strcasecmp(houzhui,arr[i])==0){
            return 1;
        }
    }
    return 0;
}
int type(char c,int is_chinese_char){
    if(is_chinese_char){
        return 2;
    }else if(c>='0'&&c<='9'){
        return 3;
    }else if((c>='a'&&c<='z')||(c>='A'&&c<='Z')){
        return 0;
    }else{
        return 1;
    }
}
int youxianji(char*str){
    char* ptr = str;
    while(*ptr=='.'){
        ptr++;
        if(*ptr=='\0'){
            return -1;
        }
    }
    unsigned char c = (unsigned char)*ptr;
    if (c >= 0xE0 && c <= 0xEF) {
        type(c, 1);
    }else{
        type(c, 0);
    }
}
int is_chinese(char*str){
    char* start = strchr(str, '.');
    int len;
    if (start == NULL) {
        len = strlen(str);
    }else{
        len = start - str;
    }
    char* ptr = str;
    int i = 0;
    while(i<len){
        unsigned char c = (unsigned char)ptr[i];
        if(!(c>=0xE0&&c<=0xEF)){
            return 0;
        }
        i += 3;
    }
    return 1;
}
int is_english(char*str){
    if(*str=='.'){
        str++;
    }
    while(*str!='\0'){
        unsigned char c = (unsigned char)str;
        if(!((c>=0x41&&c<=0x5A)||(c>=0x61&&c<=0x7A)||(c=='.'))){
            return 0;
        }
        str++;
    }
    return 1;
}
int compare_name(const void*a,const void*b){
    struct dirent** e1 = (struct dirent**)a;
    struct dirent** e2 = (struct dirent**)b;
    if(strcmp((*e1)->d_name,'.')==0){
        return -1;
    }
    if(strcmp((*e2)->d_name,'.')==0){
        return 1;
    }
    if(strcmp((*e1)->d_name,"..")==0){
        return -1;
    }
    if(strcmp((*e2)->d_name,"..")==0){
        return 1;
    }
    int d1 = youxianji((*e1)->d_name);
    int d2 = youxianji((*e2)->d_name);
    int num;
    if(d1!=d2){
        return flag_r ? (d1 - d2 ):(d2 - d1);
    }
    switch(d1){
        case 1:
            num = strcmp((*e1)->d_name, (*e2)->d_name);
            break;
        case 2:
            num = strcoll((*e1)->d_name, (*e2)->d_name);
            break;
        case 3:
            num = atoi((*e1)->d_name - (*e2)->d_name);
            break;
        case 0:
            char* cmp1 = (*e1)->d_name;
            char* cmp2 = (*e2)->d_name;
            while(*cmp1=='.'){
                cmp1++;
            }
            while(*cmp2=='.'){
                cmp2++;
            }
            num = strcasecmp(cmp1, cmp2);
            break;
        default:
            num = strcmp((*e1)->d_name, (*e2)->d_name);
    }
    return flag_r ? -num : num;
}
int compare_time(const void*a,const void*b){
    struct dirent** e1 = (struct dirent**)a;
    struct dirent** e2 = (struct dirent**)b;
    char path1[PATH_MAX];
    char path2[PATH_MAX];
    if(dir1[strlen(dir1)-1]=='/'){
        snprintf(path1, PATH_MAX, "%s%s", dir1, (*e1)->d_name);
        snprintf(path2, PATH_MAX, "%s%s", dir1, (*e2)->d_name);
    }else{
        snprintf(path1, PATH_MAX, "%s/%s", dir1, (*e1)->d_name);
        snprintf(path2, PATH_MAX, "%s/%s", dir1, (*e2)->d_name);
    }
    struct stat st1;
    struct stat st2;
    if((lstat(path1,&st1)==-1)||(lstat(path2,&st2)==-1)){
        return 0;
    }
    long num = st2.st_mtime - st1.st_mtime;
    return flag_r ? -num : num;
}
int filter(struct dirent*entry){
    return flag_a ? 1 : entry->d_name[0] != '.';
}
void print_file(char*full_path,struct dirent*entry,struct stat*st){

}
void list_file(char*dir){

}
    int main(int argc,char*argv[]){
    init_locale();
    int num;
    while((num=getopt(argc,argv,"laRsitr"))!=-1){
        switch(num){
            case 'a':
                flag_a = 1;
                break;
                case 'i':
                    flag_i = 1;
                    break;
                    case 'l':
                        flag_l = 1;
                        break;
                        case 's':
                            flag_s = 1;
                            break;
                            case 'r':
                                flag_r = 1;
                                break;
                                case 't':
                                    flag_t = 1;
                                    break;
                                    case 'R':
                                        flag_R = 1;
                                        break;
                                        case '?':
                                            fprintf(stderr, "参数无效：%c",
                                                    optopt);
        }
    }
    int dir_count = 0;
    char* dirs[PATH_MAX];
    for (int i = optind; i < argc;i++){
        dirs[dir_count++] = argv[i];
    }
    if(dir_count==0){
        dirs[dir_count++] = ".";
    }
    for (int i = 0; i < dir_count;i++){
        struct stat st;
        if(stat(dirs[i],&st)==-1){
            perror(dirs[i]);
            continue;
        }
        if(S_ISDIR(st.st_mode)){
            list_dir(dirs[i]);
        }else{
            struct dirent entry = {0};
            snprintf(entry.d_name, sizeof(entry.d_name)-1, "%s", dirs[i]);
            entry.d_name[sizeof(entry.d_name) - 1] = '\0';
            print_file(dirs[i], &entry, &st);
        if(!flag_l){
            printf("\n");
        }
    }
}
    return 0;
}