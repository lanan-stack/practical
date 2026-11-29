#include"progress_bar.h"

#define num 101
#define STYLE '#'

//进度条代码
void process_v1()
{
    char buffer[num];
    memset(buffer,'\0',sizeof(buffer));
    const char label[] = "|/-\\";
    int label_len = strlen(label);
    int cnt = 0;
    while(cnt<num)
    {
        buffer[cnt] = STYLE;
        printf("%d%%[%-100s]%c\r",cnt,buffer,label[cnt%label_len]);
        fflush(stdout);
        cnt++;
        usleep(50000);
    }
    printf("\n");
}

void process_v2(double total,double current)
{
    if(total<=0.0) return;
    if(current>total) return;

    static int cnt = 0;//保存数据段

    char buffer[num];
    memset(buffer,'\0',sizeof(buffer));

    const char label[] = "|/-\\";
    int len = strlen(label);
    int process = (int)(current/total*100);//当前进度
    int i = 0;
    for(i;i<process;i++)
    {
        buffer[i] = STYLE;
    }
    printf("%d%%[%-100s]%c\r",process,buffer,label[cnt%len]);
    fflush(stdout);
    cnt++;
    usleep(5000);

    if (current >= total)
    {
        printf("\n");
        cnt = 0;
    }
}

void process_v3(double total,double current)
{
    if(total<=0.0) return;
    if(current<0.0 || current>total) return;

    static int cnt = 0;
    const char label[] = "|/-\\";
    int len = strlen(label);
    int process = (int)(current/total*100);
    int i = 0;

    printf("%d%%[\033[32m",process);
    for(i=0;i<process;i++)
    {
        putchar(STYLE);
    }
    printf("\033[90m");
    for(i=process;i<100;i++)
    {
        putchar(' ');
    }
    printf("\033[0m]%c\r",label[cnt%len]);
    fflush(stdout);
    cnt++;
    usleep(5000);

    if(current>=total)
    {
        printf("\n");
        cnt = 0;
    }
}