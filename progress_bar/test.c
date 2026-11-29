#include"progress_bar.h"

void test1()
{
    process_v1();
}

void test2()
{
    double total = 1024.0;
    double current = 0.0;
    double speed = 0.5;
    for(;current<=total;current += speed)
    {
        process_v2(total,current);
    }
    
}

void test3()
{
    double total = 1024.0;
    double current = 0.0;
    double speed = 0.5;
    for(;current<=total;current += speed)
    {
        process_v3(total,current);
    }
}

int main()
{  
    //test1();
    //test2();
    test3();
    return 0;
}