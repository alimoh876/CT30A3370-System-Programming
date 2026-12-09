/* LUT Project 3; specification: https://github.com/remzi-arpacidusseau/ostep-projects */
/* Implementation drafted with ChatGPT; review and validate before submission. */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <errno.h>
static char **paths; static size_t np;
static void error(void){const char msg[]="An error has occurred\n"; (void)write(STDERR_FILENO,msg,sizeof msg-1);}
static void *alloc(size_t n){void *p=malloc(n);if(!p){error();exit(1);}return p;}
static char *copy(const char *s){char *p=strdup(s);if(!p){error();exit(1);}return p;}
static void setpath(char **v,size_t n){for(size_t i=0;i<np;i++)free(paths[i]);free(paths);paths=alloc((n+1)*sizeof *paths);np=n;for(size_t i=0;i<n;i++)paths[i]=copy(v[i]);}
static size_t words(char *s,char **v){size_t n=0;char *save;for(char *p=strtok_r(s," \t\r\n",&save);p;p=strtok_r(NULL," \t\r\n",&save))v[n++]=p;v[n]=NULL;return n;}
static int blank(const char *s){return s[strspn(s," \t\r\n")]=='\0';}
/* Parse one command; built-ins execute in parent, external commands in children. */
static pid_t launch(char *s){
    size_t max=strlen(s)+2;char **v=alloc(max*sizeof *v);char *target=NULL;char *r=strchr(s,'>');
    if(r){*r++='\0';if(strchr(r,'>')){error();free(v);return 0;}char **tmp=alloc(max*sizeof *tmp);size_t rn=words(r,tmp);if(rn!=1){error();free(tmp);free(v);return 0;}target=tmp[0];free(tmp);}
    size_t n=words(s,v);if(!n){if(target)error();free(v);return 0;}
    if(!strcmp(v[0],"exit")){if(n!=1||target)error();else{free(v);exit(0);}free(v);return 0;}
    if(!strcmp(v[0],"cd")){if(n!=2||target||chdir(v[1])!=0)error();free(v);return 0;}
    if(!strcmp(v[0],"path")){if(target)error();else setpath(v+1,n-1);free(v);return 0;}
    char *exe=NULL;for(size_t i=0;i<np;i++){size_t len=strlen(paths[i])+strlen(v[0])+2;char *p=alloc(len);snprintf(p,len,"%s/%s",paths[i],v[0]);if(access(p,X_OK)==0){exe=p;break;}free(p);}
    if(!exe){error();free(v);return 0;}
    pid_t pid=fork();if(pid==0){if(target){int fd=open(target,O_WRONLY|O_CREAT|O_TRUNC,0666);if(fd<0||dup2(fd,STDOUT_FILENO)<0||dup2(fd,STDERR_FILENO)<0){error();_exit(1);}if(fd>2)close(fd);}execv(exe,v);error();_exit(1);}if(pid<0)error();free(exe);free(v);return pid>0?pid:0;
}
int main(int argc,char **argv){
    if(argc>2){error();return 1;}FILE *in=stdin;if(argc==2&&!(in=fopen(argv[1],"r"))){error();return 1;}
    char *initial[]={"/bin"};setpath(initial,1);char *line=NULL;size_t cap=0;
    for(;;){if(argc==1){fputs("wish> ",stdout);fflush(stdout);}if(getline(&line,&cap,in)<0)break;if(blank(line))continue;
        /* Start every external command on the line before waiting. */
        pid_t *pids=alloc((strlen(line)+1)*sizeof *pids);size_t n=0;char *s=line;
        while(s){char *next=strchr(s,'&');if(next)*next++='\0';if(!blank(s)){pid_t p=launch(s);if(p>0)pids[n++]=p;}s=next;}
        for(size_t i=0;i<n;i++){while(waitpid(pids[i],NULL,0)<0&&errno==EINTR){}}
        free(pids);
    }
    free(line);setpath(NULL,0);free(paths);if(in!=stdin)fclose(in);return 0;
}
