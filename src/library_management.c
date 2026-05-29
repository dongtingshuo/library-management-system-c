//图书借阅管理
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define DEFAULT_SZ 1        //初始数量
#define INT_SZ 1            //每次扩容数量
#define BORROW_MAX_COUNT 1  //最大借阅额度
#define BORROW_MAX_DAY 15   //最大借阅时间



struct str_book  //图书信息
{
    int book_number;            //编号
    char book_name[20];         //书名
    char author_name[20];       //作者名
    char category_no[20];       //分类号
    char publishing_unit[20];   //出版单位
    char publication_time[20];  //出版时间
    int inventory_quantity;     //库存数量
    float prize;                //价格
    int sz_book;                //有效信息个数
    int capacity_book;          //最大容量
};

struct str_reader  //读者信息
{
    int reader_number;          //编号
    int borrowing_number;       //借阅号
    char reader_name[20];       //姓名
    int reader_passeord;        //读者密码
    int sz_reader;              //有效信息个数
    int capacity_reader;        //最大容量
    int borrow_count;           //已借阅数量
    int borrow_day;             //已借阅天数
    char borrow_book_name[20];  //已借阅书名
    char return_book_name[20];  //已归还书名
    int borrow_book_num;        //已借阅图书编号
    int return_book_num;        //已归还图书编号
    int borrow_book_state;      //借阅状态
};


//声明函数
void LogInToTheSystem(struct str_book* ps_book, struct str_reader* ps_reader);
void Administrator(struct str_book* ps_book, struct str_reader* ps_reader);
void AdministratorFunctions(struct str_book* ps_book, struct str_reader* ps_reader);
void book_information_management(struct str_book* ps_book, struct str_reader* ps_reader);
void delete_book(struct str_book* ps_book, struct str_reader* ps_reader);
void add_book(struct str_book* ps_book, struct str_reader* ps_reader);
void modify_book(struct str_book* ps_book, struct str_reader* ps_reader);
void browse_book(struct str_book* ps_book, struct str_reader* ps_reader);
void browse_book_tmp(struct str_book* ps_book, struct str_reader* ps_reader);
void search_book(struct str_book* ps_book, struct str_reader* ps_reader);
void register_reader(struct str_book* ps_book, struct str_reader* ps_reader);
void borrow_books(struct str_book* ps_book, struct str_reader* ps_reader);
void return_books(struct str_book* ps_book, struct str_reader* ps_reader);
void borrowing_form(struct str_book* ps_book, struct str_reader* ps_reader);
void change_password(struct str_book* ps_book, struct str_reader* ps_reader);
void ReadersFunctions(struct str_book* ps_book, struct str_reader* ps_reader);
void Readers(struct str_book* ps_book, struct str_reader* ps_reader);
void LogIn_reader(struct str_book* ps_book, struct str_reader* ps_reader);
void search_book_reader(struct str_book* ps_book, struct str_reader* ps_reader);
void borrowing_information_inquiry(struct str_book* ps_book, struct str_reader* ps_reader);
void reader_information_management(struct str_book* ps_book, struct str_reader* ps_reader);
void add_reader(struct str_book* ps_book, struct str_reader* ps_reader);
void delete_reader(struct str_book* ps_book, struct str_reader* ps_reader);
void modify_reader(struct str_book* ps_book, struct str_reader* ps_reader);
void search_reader(struct str_book* ps_book, struct str_reader* ps_reader);
void browse_reader(struct str_book* ps_book, struct str_reader* ps_reader);
void book_return_information_inquiry(struct str_book* ps_book, struct str_reader* ps_reader);





void add_book(struct str_book* ps_book, struct str_reader* ps_reader)     //添加图书功能
{
    if(ps_book->sz_book == ps_book->capacity_book)      //增容
    {
        struct str_book* ptr = (struct str_book*)realloc(ps_book, (ps_book->capacity_book+INT_SZ)*sizeof(struct str_book));
        if(ptr != NULL)
        {
            ps_book = ptr;
            ps_book->capacity_book += INT_SZ;
            printf("增容成功\n");
        }
        else
        {
            perror("add_book");
            printf("添加失败\n");
            AdministratorFunctions(ps_book, ps_reader);
        }
    }
    // int n = 0;
    // printf("**********请选择添加方式-> **********\n");
    // printf("*********** 1 顺序添加 **************\n");
    // printf("*********** 2 插入添加 **************\n");
    // scanf("%d", &n);
    static int num = 0;
    num ++;
    printf("请输入-> 书名 作者名 分类号 出版单位 出版时间 库存数量 价格\n");
    scanf("%s %s %s %s %s %d %f", ps_book[num].book_name, ps_book[num].author_name, ps_book[num].category_no, ps_book[num].publishing_unit, ps_book[num].publication_time, &ps_book[num].inventory_quantity, &ps_book[num].prize);
    ps_book->sz_book ++;
    ps_book[num].book_number = num;
    printf("添加图书成功\n");
    book_information_management(ps_book, ps_reader);
    //可插入添加的版本
    // if(1 == n)
    // {
    //     static int num = 0;
    //     num ++;
    //     printf("请输入-> 书名 作者名 分类号 出版单位 出版时间 库存数量 价格\n");
    //     scanf("%s %s %s %s %s %d %f", ps_book[num].book_name, ps_book[num].author_name, ps_book[num].category_no, ps_book[num].publishing_unit, ps_book[num].publication_time, &ps_book[num].inventory_quantity, &ps_book[num].prize);
    //     ps_book->sz_book ++;
    //     ps_book[num].book_number = num;
    //     printf("添加图书成功\n");
    //     book_information_management(ps_book);
    // }
    // else if(2 == n)
    // {
    //     int i = 0;
    //     for(i=1; i<=ps_book->sz_book; i++)
    //     {
    //         if(ps_book[i].book_number == 0)
    //         {
    //             printf("未被占用的编号:");
    //             printf("%d ",ps_book[i].book_number);
    //             printf("\n");
    //             printf("请输入-> 书名 作者名 分类号 出版单位 出版时间 库存数量 价格\n");
    //             scanf("%s %s %s %s %s %d %f", ps_book[i].book_name, ps_book[i].author_name, ps_book[i].category_no, ps_book[i].publishing_unit, ps_book[i].publication_time, &ps_book[i].inventory_quantity, &ps_book[i].prize);
    //             printf("添加图书成功\n");
    //             book_information_management(ps_book);
    //         }
    //         else
    //         {
    //             printf("无空余位置 请使用顺序添加\n");
    //             add_book(ps_book);
    //             break;
    //         }
    //     }
    // }
}

void add_reader(struct str_book* ps_book, struct str_reader* ps_reader)     //添加读者功能
{
    if(ps_reader->sz_reader == ps_reader->capacity_reader)      //增容
    {
        struct str_reader* ptr = (struct str_reader*)realloc(ps_reader, (ps_reader->capacity_reader+INT_SZ)*sizeof(struct str_reader));
        if(ptr != NULL)
        {
            ps_reader = ptr;
            ps_reader->capacity_reader += INT_SZ;
            printf("增容成功\n");
        }
        else
        {
            perror("add_reader");
            printf("添加失败\n");
            AdministratorFunctions(ps_book, ps_reader);
        }
    }
    int num2 = ps_reader->sz_reader;
    num2 ++;
    printf("请输入-> 姓名 已借阅数量 读者密码\n");
    scanf("%s %d %d",ps_reader[num2].reader_name, &ps_reader[num2].borrow_book_num, &ps_reader[num2].reader_passeord);
    ps_reader->sz_reader ++;
    ps_reader[num2].reader_number ++;
    ps_reader[num2].borrowing_number ++;
    printf("添加读者成功\n");
    printf("借阅号为-> %d\n", ps_reader[num2].borrowing_number);
    reader_information_management(ps_book, ps_reader);
}


void delete_book(struct str_book* ps_book, struct str_reader* ps_reader)      //删除图书功能
{
    browse_book_tmp(ps_book, ps_reader);
    int num = 0;
    int i = 0;
    printf("请输入即将删除的图书编号-> ");
    scanf("%d", &num);
    ps_book[num].book_number = 0;
    *ps_book[num].author_name = 0;
    *ps_book[num].book_name = 0;
    *ps_book[num].category_no = 0;
    ps_book[num].inventory_quantity = 0;
    ps_book[num].prize = 0;
    *ps_book[num].publication_time = 0;
    *ps_book[num].publishing_unit = 0;
    // for(i=num; i<ps_book->sz_book; i++)     //把之后的图书前移
    // {
    //     ps_book[num].book_number = ps_book[num+1].book_number = 0;
    //     *ps_book[num].author_name = *ps_book[num+1].author_name;
    //     *ps_book[num].book_name = *ps_book[num+1].book_name;
    //     *ps_book[num].category_no = *ps_book[num+1].category_no;
    //     ps_book[num].inventory_quantity = ps_book[num+1].inventory_quantity;
    //     ps_book[num].prize = ps_book[num+1].prize;
    //     *ps_book[num].publication_time = *ps_book[num+1].publication_time;
    //     *ps_book[num].publishing_unit = *ps_book[num+1].publishing_unit;
    // }
    printf("删除成功\n");
    book_information_management(ps_book, ps_reader);
}

void delete_reader(struct str_book* ps_book, struct str_reader* ps_reader)      //删除读者功能
{
    int num = 0;
    int i = 0;
    printf("请输入即将删除的读者借阅号-> ");
    scanf("%d", &num);
    ps_reader[num].borrowing_number = 0;
    *ps_reader[num].reader_name = 0;
    ps_reader[num].reader_number = 0;
    ps_reader[num].reader_passeord = 0;
    printf("删除成功\n");
    reader_information_management(ps_book, ps_reader);
}


void modify_book(struct str_book* ps_book, struct str_reader* ps_reader)      //修改图书功能
{
    browse_book_tmp(ps_book, ps_reader);
    int num = 0;
    printf("请输入需要修改的图书编号-> ");
    scanf("%d", &num);
    while(1)
    {
        printf("************请选择需要修改的参数*************\n");
        printf("***************** 1 书名 *****************\n");
        printf("***************** 2 作者名 ****************\n");
        printf("***************** 3 分类号 ****************\n");
        printf("***************** 4 出版单位 ***************\n");
        printf("***************** 5 出版时间 ***************\n");
        printf("***************** 6 库存数量 ***************\n");
        printf("***************** 7 价格 *******************\n");
        printf("***************** 8 返回主菜单 **************\n");
        printf("***************** 9 退出程序 ****************\n");
        int input = 0;
        scanf("%d", &input);
        if(1 == input)
        {
            printf("请输入修改后的书名-> ");
            scanf("%s", ps_book[num].book_name);
            printf("修改成功\n");
            book_information_management(ps_book, ps_reader);
            break;
        }
        else if(2 == input)
        {
            printf("请输入修改后的作者名-> ");
            scanf("%s", ps_book[num].author_name);
            printf("修改成功\n");
            book_information_management(ps_book, ps_reader);
            break;
        }
        else if(3 == input)
        {
            printf("请输入修改后的分类号-> ");
            scanf("%s", ps_book[num].category_no);
            printf("修改成功\n");
            book_information_management(ps_book, ps_reader);
            break;
        }
        else if(4 == input)
        {
            printf("请输入修改后的出版单位-> ");
            scanf("%s", ps_book[num].publishing_unit);
            printf("修改成功\n");
            book_information_management(ps_book, ps_reader);
            break;
        }
        else if(5 == input)
        {
            printf("请输入修改后的出版时间-> ");
            scanf("%s", ps_book[num].publication_time);
            printf("修改成功\n");
            book_information_management(ps_book, ps_reader);
            break;
        }
        else if(6 == input)
        {
            printf("请输入修改后的库存数量-> ");
            scanf("%d", &ps_book[num].inventory_quantity);
            printf("修改成功\n");
            book_information_management(ps_book, ps_reader);
            break;
        }
        else if(7 == input)
        {
            printf("请输入修改后的价格-> ");
            scanf("%f", &ps_book[num].prize);
            printf("修改成功\n");
            book_information_management(ps_book, ps_reader);
            break;
        }
        else if(8 == input)
        {
            book_information_management(ps_book, ps_reader);
            break;
        }
        else if(9 == input)
        {
            free(ps_book);
            ps_book = NULL; 
            free(ps_reader);
            ps_reader = NULL;
            printf("**********欢迎再次使用**********\n");
            exit(0);
        }
        else
        {
            printf("输入错误 请重新输入\n");
        }
    }
}

void modify_reader(struct str_book* ps_book, struct str_reader* ps_reader)      //修改读者功能
{
    int num = 0;
    printf("请输入需要修改的读者借阅号-> ");
    scanf("%d", &num);
    while(1)
    {
        printf("************请选择需要修改的参数*************\n");
        printf("***************** 1 姓名 *****************\n");
        printf("***************** 2 密码 ****************\n");
        printf("***************** 3 返回主菜单 **************\n");
        printf("***************** 4 退出程序 ****************\n");
        int input = 0;
        scanf("%d", &input);
        if(1 == input)
        {
            printf("请输入修改后的姓名-> ");
            scanf("%s", ps_reader[num].reader_name);
            printf("修改成功\n");
            reader_information_management(ps_book, ps_reader);
            break;
        }
        else if(2 == input)
        {
            printf("请输入修改后的密码-> ");
            scanf("%d", &ps_reader[num].reader_passeord);
            printf("修改成功\n");
            reader_information_management(ps_book, ps_reader);
            break;
        }
        else if(3 == input)
        {
            reader_information_management(ps_book, ps_reader);
            break;
        }
        else if(4 == input)
        {
            free(ps_book);
            ps_book = NULL;
            free(ps_reader);
            ps_reader = NULL;
            printf("**********欢迎再次使用**********\n");
            exit(0);
        }
        else
        {
            printf("输入错误 请重新输入\n");
        }
    }
}


void browse_book(struct str_book* ps_book, struct str_reader* ps_reader)      //浏览图书功能
{
    int i = 0;
    int input = 0;
    printf("***********************************\n");
    printf("***********************************\n");
    for(i=1; i<=ps_book->sz_book; i++)
    {
        printf("编号\t\t书名\t\t作者名\t\t分类号\t\t出版单位\t\t出版时间\t\t库存数量\t\t价格\n");
        printf("%d\t\t%s\t\t%s\t\t%s\t\t%s\t\t\t%s\t\t\t%d\t\t\t%.2f\n",ps_book[i].book_number, ps_book[i].book_name, ps_book[i].author_name, ps_book[i].category_no, ps_book[i].publishing_unit, ps_book[i].publication_time, ps_book[i].inventory_quantity, ps_book[i].prize);
    }
    printf("***********************************\n");
    printf("***********************************\n");
    while(1)
    {
        printf("输入 1 回到主菜单-> ");
        scanf("%d", &input);
        if(input)
        {
            book_information_management(ps_book, ps_reader);
            break;
        }
        else
        {
            printf("输入错误 请重新输入\n");
        }
    }
}

void browse_book_tmp(struct str_book* ps_book, struct str_reader* ps_reader)      //浏览图书功能(内置版)
{
    int i = 0;
    printf("***********************************\n");
    printf("***********************************\n");
    for(i=1; i<=ps_book->sz_book; i++)
    {
        printf("编号\t\t书名\t\t作者名\t\t分类号\t\t出版单位\t\t出版时间\t\t库存数量\t\t价格\n");
        printf("%d\t\t%s\t\t%s\t\t%s\t\t%s\t\t\t%s\t\t\t%d\t\t\t%.2f\n",ps_book[i].book_number, ps_book[i].book_name, ps_book[i].author_name, ps_book[i].category_no, ps_book[i].publishing_unit, ps_book[i].publication_time, ps_book[i].inventory_quantity, ps_book[i].prize);
    }
    printf("***********************************\n");
    printf("***********************************\n");
}

void browse_reader(struct str_book* ps_book, struct str_reader* ps_reader)      //浏览图读者功能
{
    int i = 0;
    int input = 0;
    printf("***********************************\n");
    printf("***********************************\n");
    for(i=1; i<=ps_reader->sz_reader; i++)
    {
        printf("借阅号\t\t姓名\n");
        printf("%d\t\t%s\n", ps_reader[i].borrow_count, ps_reader[i].reader_name);
    }
    printf("***********************************\n");
    printf("***********************************\n");
    while(1)
    {
        printf("输入 1 回到主菜单-> ");
        scanf("%d", &input);
        if(input)
        {
            reader_information_management(ps_book, ps_reader);
            break;
        }
        else
        {
            printf("输入错误 请重新输入\n");
        }
    }
}


void search_book(struct str_book* ps_book, struct str_reader* ps_reader)      //查询图书功能
{
    while(1)
    {
        printf("***********************************\n");
        printf("************请选择查询条件************\n");
        printf("************** 1 书名 **************\n");
        printf("************** 2 作者名 *************\n");
        printf("************** 3 出版单位 ***********\n");
        printf("************** 4 出版时间 ***********\n");
        printf("************** 5 返回主页 ***********\n");
        printf("************** 6 退出程序 ***********\n");
        printf("***********************************\n");
        int num = 0;
        scanf("%d", &num);
        char ch[20] = {0};
        if(1 == num)
        {
            printf("请输入书名-> ");
            scanf("%s", ch);
            int i = 0;
            for(i=1; i<=ps_book->sz_book; i++)
            {
                if(strcmp(ps_book[i].book_name, ch) == 0)
                {
                    printf("编号\t\t书名\t\t作者名\t\t分类号\t\t出版单位\t\t出版时间\t\t库存数量\t\t价格\n");
                    printf("%d\t\t%s\t\t%s\t\t%s\t\t%s\t\t\t%s\t\t\t%d\t\t\t%.2f\n",ps_book[i].book_number, ps_book[i].book_name, ps_book[i].author_name, ps_book[i].category_no, ps_book[i].publishing_unit, ps_book[i].publication_time, ps_book[i].inventory_quantity, ps_book[i].prize);
                    search_book(ps_book, ps_reader);
                    break;
                }
            }
            if(i == (ps_book->sz_book == i-1))
            {
                printf("未查询到相关书籍\n");
                search_book(ps_book, ps_reader);
            }
            break;
        }
        else if(2 == num)
        {
            printf("请输入作者名-> ");
            scanf("%s", ch);
            int i = 0;
            for(i=1; i<=ps_book->sz_book; i++)
            {
                if(strcmp(ps_book[i].author_name, ch) == 0)
                {
                    printf("编号\t\t书名\t\t作者名\t\t分类号\t\t出版单位\t\t出版时间\t\t库存数量\t\t价格\n");
                    printf("%d\t\t%s\t\t%s\t\t%s\t\t%s\t\t\t%s\t\t\t%d\t\t\t%.2f\n",ps_book[i].book_number, ps_book[i].book_name, ps_book[i].author_name, ps_book[i].category_no, ps_book[i].publishing_unit, ps_book[i].publication_time, ps_book[i].inventory_quantity, ps_book[i].prize);
                    search_book(ps_book, ps_reader);
                    break;
                }
            }
            if(ps_book->sz_book == i-1)
            {
                printf("未查询到相关书籍\n");
                search_book(ps_book, ps_reader);
            }
            break;
        }
        else if(3 == num)
        {
            printf("请输入出版单位-> ");
            scanf("%s", ch);
            int i = 0;
            for(i=1; i<=ps_book->sz_book; i++)
            {
                if(strcmp(ps_book[i].publishing_unit, ch) == 0)
                {
                    printf("编号\t\t书名\t\t作者名\t\t分类号\t\t出版单位\t\t出版时间\t\t库存数量\t\t价格\n");
                    printf("%d\t\t%s\t\t%s\t\t%s\t\t%s\t\t\t%s\t\t\t%d\t\t\t%.2f\n",ps_book[i].book_number, ps_book[i].book_name, ps_book[i].author_name, ps_book[i].category_no, ps_book[i].publishing_unit, ps_book[i].publication_time, ps_book[i].inventory_quantity, ps_book[i].prize);
                    search_book(ps_book, ps_reader);
                    break;
                }
            }
            if(ps_book->sz_book == i-1)
            {
                printf("未查询到相关书籍\n");
                search_book(ps_book, ps_reader);
            }
            break;
        }
        else if(4 == num)
        {
            printf("请输入出版时间-> ");
            scanf("%s", ch);
            int i = 0;
            for(i=1; i<=ps_book->sz_book; i++)
            {
                if(strcmp(ps_book[i].publication_time, ch) == 0)
                {
                    printf("编号\t\t书名\t\t作者名\t\t分类号\t\t出版单位\t\t出版时间\t\t库存数量\t\t价格\n");
                    printf("%d\t\t%s\t\t%s\t\t%s\t\t%s\t\t\t%s\t\t\t%d\t\t\t%.2f\n",ps_book[i].book_number, ps_book[i].book_name, ps_book[i].author_name, ps_book[i].category_no, ps_book[i].publishing_unit, ps_book[i].publication_time, ps_book[i].inventory_quantity, ps_book[i].prize);
                    search_book(ps_book, ps_reader);
                    break;
                }
            }
            if(ps_book->sz_book == i-1)
            {
                printf("未查询到相关书籍\n");
                search_book(ps_book, ps_reader);
            }
            break;
        }
        else if(5 == num)
        {
            book_information_management(ps_book, ps_reader);
            break;
        }
        else if(6 == num)
        {
            free(ps_book);
            ps_book = NULL; 
            free(ps_reader);
            ps_reader = NULL;
            printf("**********欢迎再次使用**********\n");
            exit(0);
        }
        else
        {
            printf("输入错误 请重新输入\n");
        }
    }
}

void search_reader(struct str_book* ps_book, struct str_reader* ps_reader)      //查询读者功能
{
    while(1)
    {
        printf("***********************************\n");
        printf("************请选择查询条件************\n");
        printf("************** 1 借阅号 **************\n");
        printf("************** 2 姓名 *************\n");
        printf("************** 3 返回主页 ***********\n");
        printf("************** 4 退出程序 ***********\n");
        printf("***********************************\n");
        int num = 0;
        scanf("%d", &num);
        char ch[20] = {0};
        int n = 0;
        if(1 == num)
        {
            printf("请输入借阅号-> ");
            scanf("%d", &n);
            int i = 0;
            for(i=1; i<=ps_reader->sz_reader; i++)
            {
                if(n == ps_reader[i].borrowing_number)
                {
                    printf("借阅号\t\t姓名\n");
                    printf("%d\t\t%s\n", ps_reader[i].borrow_count, ps_reader[i].reader_name);
                    search_reader(ps_book, ps_reader);
                    break;
                }
            }
            if(i == (ps_reader->sz_reader == i-1))
            {
                printf("未查询到相关读者\n");
                search_reader(ps_book, ps_reader);
            }
            break;
        }
        else if(2 == num)
        {
            printf("请输入姓名-> ");
            scanf("%s", ch);
            int i = 0;
            for(i=1; i<=ps_reader->sz_reader; i++)
            {
                if(strcmp(ps_reader[i].reader_name, ch) == 0)
                {
                    printf("借阅号\t\t姓名\n");
                    printf("%d\t\t%s\n", ps_reader[i].borrow_count, ps_reader[i].reader_name);
                    search_reader(ps_book, ps_reader);
                    break;
                }
            }
            if(i == (ps_reader->sz_reader == i-1))
            {
                printf("未查询到相关读者\n");
                search_reader(ps_book, ps_reader);
            }
            break;
        }
        else if(3 == num)
        {
            reader_information_management(ps_book, ps_reader);
            break;
        }
        else if(4 == num)
        {
            free(ps_book);
            ps_book = NULL; 
            free(ps_reader);
            ps_reader = NULL;
            printf("**********欢迎再次使用**********\n");
            exit(0);
        }
        else
        {
            printf("输入错误 请重新输入\n");
        }
    }
}

void search_book_reader(struct str_book* ps_book, struct str_reader* ps_reader)      //查询图书功能(读者版)
{
    while(1)
    {
        printf("***********************************\n");
        printf("************请选择查询条件************\n");
        printf("************** 1 书名 **************\n");
        printf("************** 2 作者名 *************\n");
        printf("************** 3 出版单位 ***********\n");
        printf("************** 4 出版时间 ***********\n");
        printf("************** 5 返回主页 ***********\n");
        printf("************** 6 退出程序 ***********\n");
        printf("***********************************\n");
        int num = 0;
        scanf("%d", &num);
        char ch[20] = {0};
        if(1 == num)
        {
            printf("请输入书名-> ");
            scanf("%s", ch);
            int i = 0;
            for(i=1; i<=ps_book->sz_book; i++)
            {
                if(strcmp(ps_book[i].book_name, ch) == 0)
                {
                    printf("编号\t\t书名\t\t作者名\t\t分类号\t\t出版单位\t\t出版时间\t\t库存数量\t\t价格\n");
                    printf("%d\t\t%s\t\t%s\t\t%s\t\t%s\t\t\t%s\t\t\t%d\t\t\t%.2f\n",ps_book[i].book_number, ps_book[i].book_name, ps_book[i].author_name, ps_book[i].category_no, ps_book[i].publishing_unit, ps_book[i].publication_time, ps_book[i].inventory_quantity, ps_book[i].prize);
                    search_book_reader(ps_book, ps_reader);
                    break;
                }
            }
            if(i == (ps_book->sz_book == i-1))
            {
                printf("未查询到相关书籍\n");
                search_book_reader(ps_book, ps_reader);
            }
            break;
        }
        else if(2 == num)
        {
            printf("请输入作者名-> ");
            scanf("%s", ch);
            int i = 0;
            for(i=1; i<=ps_book->sz_book; i++)
            {
                if(strcmp(ps_book[i].author_name, ch) == 0)
                {
                    printf("编号\t\t书名\t\t作者名\t\t分类号\t\t出版单位\t\t出版时间\t\t库存数量\t\t价格\n");
                    printf("%d\t\t%s\t\t%s\t\t%s\t\t%s\t\t\t%s\t\t\t%d\t\t\t%.2f\n",ps_book[i].book_number, ps_book[i].book_name, ps_book[i].author_name, ps_book[i].category_no, ps_book[i].publishing_unit, ps_book[i].publication_time, ps_book[i].inventory_quantity, ps_book[i].prize);
                    search_book_reader(ps_book, ps_reader);
                    break;
                }
            }
            if(ps_book->sz_book == i-1)
            {
                printf("未查询到相关书籍\n");
                search_book_reader(ps_book, ps_reader);
            }
            break;
        }
        else if(3 == num)
        {
            printf("请输入出版单位-> ");
            scanf("%s", ch);
            int i = 0;
            for(i=1; i<=ps_book->sz_book; i++)
            {
                if(strcmp(ps_book[i].publishing_unit, ch) == 0)
                {
                    printf("编号\t\t书名\t\t作者名\t\t分类号\t\t出版单位\t\t出版时间\t\t库存数量\t\t价格\n");
                    printf("%d\t\t%s\t\t%s\t\t%s\t\t%s\t\t\t%s\t\t\t%d\t\t\t%.2f\n",ps_book[i].book_number, ps_book[i].book_name, ps_book[i].author_name, ps_book[i].category_no, ps_book[i].publishing_unit, ps_book[i].publication_time, ps_book[i].inventory_quantity, ps_book[i].prize);
                    search_book_reader(ps_book, ps_reader);
                    break;
                }
            }
            if(ps_book->sz_book == i-1)
            {
                printf("未查询到相关书籍\n");
                search_book_reader(ps_book, ps_reader);
            }
            break;
        }
        else if(4 == num)
        {
            printf("请输入出版时间-> ");
            scanf("%s", ch);
            int i = 0;
            for(i=1; i<=ps_book->sz_book; i++)
            {
                if(strcmp(ps_book[i].publication_time, ch) == 0)
                {
                    printf("编号\t\t书名\t\t作者名\t\t分类号\t\t出版单位\t\t出版时间\t\t库存数量\t\t价格\n");
                    printf("%d\t\t%s\t\t%s\t\t%s\t\t%s\t\t\t%s\t\t\t%d\t\t\t%.2f\n",ps_book[i].book_number, ps_book[i].book_name, ps_book[i].author_name, ps_book[i].category_no, ps_book[i].publishing_unit, ps_book[i].publication_time, ps_book[i].inventory_quantity, ps_book[i].prize);
                    search_book_reader(ps_book, ps_reader);
                    break;
                }
            }
            if(ps_book->sz_book == i-1)
            {
                printf("未查询到相关书籍\n");
                search_book_reader(ps_book, ps_reader);
            }
            break;
        }
        else if(5 == num)
        {
            ReadersFunctions(ps_book, ps_reader);
            break;
        }
        else if(6 == num)
        {
            free(ps_book);
            ps_book = NULL; 
            free(ps_reader);
            ps_reader = NULL;
            printf("**********欢迎再次使用**********\n");
            exit(0);
        }
        else
        {
            printf("输入错误 请重新输入\n");
        }
    }
}




void book_information_management(struct str_book* ps_book, struct str_reader* ps_reader)      //图书信息管理功能
{
    int function_book = 0;
    while(1)
    {
        printf("***********************************\n");
        printf("***********请输入数字选择功能->********\n");
        printf("************** 1 添加 *************\n");
        printf("************** 2 删除 *************\n");
        printf("************** 3 修改 *************\n");
        printf("************** 4 查询 **************\n");
        printf("************** 5 浏览 **************\n");
        printf("************** 6 返回主页 ***********\n");
        printf("************** 7 退出程序 ***********\n");
        printf("***********************************\n");
        scanf("%d", &function_book);
        if(1 == function_book)
        {
            add_book(ps_book, ps_reader);
            break;
        }
        else if(2 == function_book)
        {
            delete_book(ps_book, ps_reader);
            break;
        }
        else if(3 == function_book)
        {
            modify_book(ps_book, ps_reader);
            break;
        }
        else if(4 == function_book)
        {
            search_book(ps_book, ps_reader);
            break;
        }
        else if(5 == function_book)
        {
            browse_book(ps_book, ps_reader);
            break;
        }
        else if(6 == function_book)
        {
            AdministratorFunctions(ps_book, ps_reader);
        }
        else if(7 == function_book)
        {
            free(ps_book);
            ps_book = NULL;
            free(ps_reader);
            ps_reader = NULL;
            printf("**********欢迎再次使用**********\n");
            exit(0);
        }
        else
        {
            printf("输入错误 请重新输入\n");
        }
        }
}

void borrowing_information_inquiry(struct str_book* ps_book, struct str_reader* ps_reader) //借阅信息查询
{
    while(1)
    {
        int num = 0;
        printf("***********************************\n");
        printf("************请选择查询条件************\n");
        printf("************** 1 全部借阅记录 ********\n");
        printf("************** 2 书名 **************\n");
        printf("************** 3 借阅人姓名 *********\n");
        printf("************** 4 返回主页 ***********\n");
        printf("************** 5 退出程序 ***********\n");
        printf("***********************************\n");
        scanf("%d", &num);
        if(1 == num)
        {
            borrowing_form(ps_book, ps_reader);
            borrowing_information_inquiry(ps_book, ps_reader);
            break;
        }
        else if(2 == num)
        {
            char arr[20] = {0};
            int i = 0;
            printf("请输入书名-> ");
            scanf("%s", arr);
            printf("*****************************************\n");
            for(i=1; i<=ps_reader->sz_reader; i++)
            {
                char state[10] = {0};
                if(strcmp(arr, ps_reader[i].borrow_book_name) == 0)
                {
                    if(1 == ps_reader[i].borrow_book_state)
                    {
                        strcpy(state, "no return");
                    }
                    else
                    {
                        strcpy(state, "return");
                    }
                    printf("借阅号\t\t姓名\t\t图书编号\t\t\t图书名\t\t\t状态\n");
                    printf("%d\t\t%s\t\t%d\t\t%s\t\t%s\n", ps_reader[i].borrow_count, ps_reader[i].reader_name, ps_reader[i].borrow_book_num, ps_reader[i].borrow_book_name, state);
                    borrowing_information_inquiry(ps_book, ps_reader);
                    break;
                }
                else
                {
                    printf("此书未被借阅\n");
                    borrowing_information_inquiry(ps_book, ps_reader);
                    break;
                }
            }
        }
        else if(3 == num)
        {
            char arr[20] = {0};
            int i = 0;
            printf("请输入借阅人姓名-> ");
            scanf("%s", arr);
            printf("*****************************************\n");
            for(i=1; i<=ps_reader->sz_reader; i++)
            {
                char state[10] = {0};
                if(strcmp(arr, ps_reader[i].reader_name) == 0)
                {
                    if(1 == ps_reader[i].borrow_book_state)
                    {
                        strcpy(state, "no return");
                    }
                    else
                    {
                        strcpy(state, "return");
                    }
                    printf("借阅号\t\t姓名\t\t图书编号\t\t\t图书名\t\t\t状态\n");
                    printf("%d\t\t%s\t\t%d\t\t%s\t\t%s\n", ps_reader[i].borrow_count, ps_reader[i].reader_name, ps_reader[i].borrow_book_num, ps_reader[i].borrow_book_name, state);
                    borrowing_information_inquiry(ps_book, ps_reader);
                    break;
                }
                else
                {
                    printf("此书未被借阅\n");
                    borrowing_information_inquiry(ps_book, ps_reader);
                    break;
                }
            }
        }
        else if(4 == num)
        {
            AdministratorFunctions(ps_book, ps_reader);
            break;
        }
        else if(5 == num)
        {
            free(ps_book);
            ps_book = NULL;
            free(ps_reader);
            ps_reader = NULL;
            printf("**********欢迎再次使用**********\n");
            exit(0);
        }
        else
        {
            printf("输入错误 请重新输入\n");
        }
    }
}

void reader_information_management(struct str_book* ps_book, struct str_reader* ps_reader)  //读者信息管理
{
    int function_reader = 0;
    while(1)
    {
        printf("***********************************\n");
        printf("***********请输入数字选择功能->********\n");
        printf("************** 1 添加 *************\n");
        printf("************** 2 删除 *************\n");
        printf("************** 3 修改 *************\n");
        printf("************** 4 查询 **************\n");
        printf("************** 5 浏览 **************\n");
        printf("************** 6 返回主页 ***********\n");
        printf("************** 7 退出程序 ***********\n");
        printf("***********************************\n");
        scanf("%d", &function_reader);
        if(1 == function_reader)
        {
            add_reader(ps_book, ps_reader);
            break;
        }
        else if(2 == function_reader)
        {
            delete_reader(ps_book, ps_reader);
            break;
        }
        else if(3 == function_reader)
        {
            modify_reader(ps_book, ps_reader);
            break;
        }
        else if(4 == function_reader)
        {
            search_reader(ps_book, ps_reader);
            break;
        }
        else if(5 == function_reader)
        {
            browse_reader(ps_book, ps_reader);
            break;
        }
        else if(6 == function_reader)
        {
            AdministratorFunctions(ps_book, ps_reader);
        }
        else if(7 == function_reader)
        {
            free(ps_book);
            ps_book = NULL;
            free(ps_reader);
            ps_reader = NULL;
            printf("**********欢迎再次使用**********\n");
            exit(0);
        }
        else
        {
            printf("输入错误 请重新输入\n");
        }
    }
}

void book_return_information_inquiry(struct str_book* ps_book, struct str_reader* ps_reader) //还书信息查询
{
    while(1)
    {
        int num = 0;
        printf("***********************************\n");
        printf("************请选择查询条件************\n");
        printf("************** 1 书名 **************\n");
        printf("************** 2 借阅人姓名 *********\n");
        printf("************** 3 返回主页 ***********\n");
        printf("************** 4 退出程序 ***********\n");
        printf("***********************************\n");
        scanf("%d", &num);
        if(1 == num)
        {
            char arr[20] = {0};
            int i = 0;
            printf("请输入书名-> ");
            scanf("%s", arr);
            printf("*****************************************\n");
            for(i=1; i<=ps_reader->sz_reader; i++)
            {
                char state[10] = {0};
                if(strcmp(arr, ps_reader[i].return_book_name) == 0)
                {
                    printf("借阅号\t\t姓名\t\t图书编号\t\t\t图书名\n");
                    printf("%d\t\t%s\t\t%d\t\t%s\n", ps_reader[i].borrow_count, ps_reader[i].reader_name, ps_reader[i].borrow_book_num, ps_reader[i].return_book_name);
                    book_return_information_inquiry(ps_book, ps_reader);
                    break;
                }
                else
                {
                    printf("此书未被归还\n");
                    book_return_information_inquiry(ps_book, ps_reader);
                    break;
                }
            }
        }
        else if(2 == num)
        {
            char arr[20] = {0};
            int i = 0;
            printf("请输入借阅人姓名-> ");
            scanf("%s", arr);
            printf("*****************************************\n");
            for(i=1; i<=ps_reader->sz_reader; i++)
            {
                char state[10] = {0};
                if(strcmp(arr, ps_reader[i].reader_name) == 0)
                {
                    printf("借阅号\t\t姓名\t\t图书编号\t\t\t图书名\n");
                    printf("%d\t\t%s\t\t%d\t\t%s\n", ps_reader[i].borrow_count, ps_reader[i].reader_name, ps_reader[i].borrow_book_num, ps_reader[i].return_book_name);
                    book_return_information_inquiry(ps_book, ps_reader);
                    break;
                }
                else
                {
                    printf("此书未被归还\n");
                    book_return_information_inquiry(ps_book, ps_reader);
                    break;
                }
            }
        }
        else if(3 == num)
        {
            book_information_management(ps_book, ps_reader);
            break;
        }
        else if(4 == num)
        {
            free(ps_book);
            ps_book = NULL;
            free(ps_reader);
            ps_reader = NULL;
            printf("**********欢迎再次使用**********\n");
            exit(0);
        }
        else
        {
            printf("输入错误 请重新输入\n");
        }
    }
}

void AdministratorFunctions(struct str_book* ps_book, struct str_reader* ps_reader)   //管理员功能
{
    int function_admin = 0;
    while(1)
    {
        printf("*****************************************\n");
        printf("*************请输入数字选择功能**************\n");
        printf("************** 1 图书信息管理 *************\n");
        printf("************** 2 读者信息管理 *************\n");
        printf("************** 3 查询书籍    *************\n");
        printf("************** 4 借阅信息查询 **************\n");
        printf("************** 5 还书信息查询 **************\n");
        printf("************** 6 选择登录方式 **************\n");
        printf("************** 7 退出程序    **************\n");
        printf("*****************************************\n");
        scanf("%d", &function_admin);
        if(1 == function_admin)
        {
            book_information_management(ps_book, ps_reader);
            break;
        }
        else if(2 == function_admin)
        {
            reader_information_management(ps_book, ps_reader);
            break;
        }
        else if(3 == function_admin)
        {
            search_book(ps_book, ps_reader);            
            break;
        }
        else if(4 == function_admin)
        {
            borrowing_information_inquiry(ps_book, ps_reader);
            break;
        }
        else if(5 == function_admin)
        {
            book_return_information_inquiry(ps_book, ps_reader);
            break;
        }
        else if(6 == function_admin)
        {
            LogInToTheSystem(ps_book, ps_reader);
            break;
        }

        else if(7 == function_admin)
        {
            free(ps_book);
            ps_book = NULL;
            free(ps_reader);
            ps_reader = NULL;
            printf("**********欢迎再次使用**********\n");
            exit(0);
        }
        else
        {
            printf("输入错误 请重新输入\n");
        }
    }
}


void Administrator(struct str_book* ps_book, struct str_reader* ps_reader)    //管理员密码登录
{
    char password[10] = {0};
    printf("请输入密码-> ");    //密码为admin
    scanf("%s", password);
    if(strcmp(password, "admin") == 0)
    {
        AdministratorFunctions(ps_book, ps_reader);
    }
    else
    {
        printf("密码错误\n");
        Administrator(ps_book, ps_reader);
    }
}

void register_reader(struct str_book* ps_book, struct str_reader* ps_reader)        //读者注册
{
    if(ps_reader->sz_reader == ps_reader->capacity_reader)      //增容
    {
        struct str_reader* ptr = (struct str_reader*)realloc(ps_reader, (ps_reader->capacity_reader+INT_SZ)*sizeof(struct str_reader));
        if(ptr != NULL)
        {
            ps_reader = ptr;
            ps_reader->capacity_reader += INT_SZ;
            printf("增容成功\n");
        }
        else
        {
            perror("register_reader");
            printf("注册失败\n");
            ReadersFunctions(ps_book, ps_reader);
        }
    }

    static int num1 = 0;
    num1 ++;
    printf("请输入新密码-> ");
    scanf("%d", &ps_reader[num1].reader_passeord);
    ps_reader[num1].reader_number = num1;
    printf("请输入姓名-> ");
    scanf("%s", ps_reader[num1].reader_name);
    ps_reader->sz_reader ++;
    ps_reader[num1].borrowing_number = num1;
    printf("注册成功\n");
    printf("您的借阅号为-> %d\n", ps_reader[num1].borrowing_number);
    ps_reader[num1].borrow_count = 0;
    ReadersFunctions(ps_book, ps_reader);
}

void borrow_books(struct str_book* ps_book, struct str_reader* ps_reader)       //读者借书
{
    int num = 0;
    int book = 0;
    printf("请输入您的借阅号-> ");
    scanf("%d", &num);
    if(ps_reader[num].borrow_count >= BORROW_MAX_COUNT)
    {
        printf("已超过借阅最大数量\n");
        ReadersFunctions(ps_book, ps_reader);
    }
    else
    {
        browse_book_tmp(ps_book, ps_reader);
        printf("请选择您要借阅的图书编号-> ");
        scanf("%d", &book);
        if(ps_book[book].inventory_quantity <1)
        {
            printf("借阅失败 库存不足\n");
            borrow_books(ps_book, ps_reader);
        }
        else
        {
            printf("借阅成功\n");
            ps_book[book].inventory_quantity --;     
            ps_reader[num].borrow_count ++;
            strcpy(ps_reader[num].borrow_book_name, ps_book[book].book_name);
            ps_reader[num].borrow_book_num = ps_book[book].book_number;
            ps_reader[num].borrow_book_state = 1;
            ReadersFunctions(ps_book, ps_reader);
        }
    }
}

void return_books(struct str_book* ps_book, struct str_reader* ps_reader)       //读者还书
{
    int day = 0;
    int num = 0;
    int book = 0;
    float money = 0;
    printf("请输入已借阅天数-> ");
    scanf("%d", &day);
    printf("请输入您的借阅号-> ");
    scanf("%d", &num);
    if(0 == ps_reader[num].borrow_book_num)
    {
        printf("已全部归还\n");
        ReadersFunctions(ps_book, ps_reader);
    }
    else
    {
        if((day <=BORROW_MAX_DAY))
        {
            printf("***************您的借阅表*********************\n");
            printf("借阅号\t\t姓名\t\t图书编号\t\t图书名\n");
            printf("%d\t\t%s\t\t%d\t\t\t%s\n", ps_reader[num].borrowing_number, ps_reader[num].reader_name, ps_reader[num].borrow_book_num, ps_reader[num].borrow_book_name);
            printf("*****************************************\n");
            printf("请输入归还的图书编号-> ");
            scanf("%d", &book);
            ps_reader[num].borrow_book_num = 0;
            strcpy(ps_reader[num].borrow_book_name, " ");
            ps_reader[num].borrow_book_state = 0;
            printf("还书成功\n");
            strcpy(ps_reader[num].return_book_name, ps_reader[num].borrow_book_name);
            ps_reader[num].return_book_num = ps_reader[num].borrow_book_num;
            ps_reader[num].borrow_count --;
            ps_book[num].inventory_quantity ++;
            ReadersFunctions(ps_book, ps_reader);
        }
        else
        {
            money = (day - BORROW_MAX_DAY)*0.1;
            printf("***************您的借阅表*********************\n");
            printf("借阅号\t\t姓名\t\t图书编号\t\t图书名\n");
            printf("%d\t\t%s\t\t%d\t\t\t%s\n", ps_reader[num].borrowing_number, ps_reader[num].reader_name, ps_reader[num].borrow_book_num, ps_reader[num].borrow_book_name);
            printf("*****************************************\n");
            printf("请输入归还的图书编号-> ");
            scanf("%d", &book);
            printf("您已超期%d天\n", day-BORROW_MAX_DAY);
            printf("请支付%.1f元\n", money);
            ps_reader[num].borrow_book_num = 0;
            strcpy(ps_reader[num].borrow_book_name, " ");
            printf("还书成功\n");
            strcpy(ps_reader[num].return_book_name, ps_reader[num].borrow_book_name);
            ps_reader[num].return_book_num = ps_reader[num].borrow_book_num;
            ps_reader[num].borrow_count --;
            ps_book[num].inventory_quantity ++;
            ReadersFunctions(ps_book, ps_reader);
        }
    }
}

void change_password(struct str_book* ps_book, struct str_reader* ps_reader)        // 读者修改密码
{
    int password = 0;
    int num = 0;
    printf("请输入您的借阅号-> ");
    scanf("%d", &num);
    printf("请输入新密码-> ");
    scanf("%d", &password);
    ps_reader[num].reader_passeord = password;
    printf("修改成功\n");
    ReadersFunctions(ps_book, ps_reader);
}

void borrowing_form(struct str_book* ps_book, struct str_reader* ps_reader)        //借阅表
{
    int i = 0;
    char state[10] = {0};
    printf("*****************************************\n");
    printf("***************借阅表*********************\n");
    printf("借阅号\t\t姓名\t\t图书编号\t\t图书名\t\t状态\n");
    for(i=1; i<=ps_reader->sz_reader; i++)
    {
        if(1 == ps_reader[i].borrow_book_state)
        {
            strcpy(state, "no return");
        }
        else
        {
            strcpy(state, "return");
        }
        printf("%d\t\t%s\t\t%d\t\t%s\t\t%s\n", ps_reader[i].borrow_count, ps_reader[i].reader_name, ps_reader[i].borrow_book_num, ps_reader[i].borrow_book_name, state);
    }
    printf("*****************************************\n");
}


void ReadersFunctions(struct str_book* ps_book, struct str_reader* ps_reader)     //读者功能
{
    int function_reader = 0;
    while(1)
    {
        printf("*****************************************\n");
        printf("*************请输入数字选择功能**************\n");
        printf("************** 1 注册  ********************\n");
        printf("************** 2 图书查询 ******************\n");
        printf("************** 3 借书 **********************\n");
        printf("************** 4 还书 **********************\n");
        printf("************** 5 修改密码 *******************\n");
        printf("************** 6 选择登录方式 *****************\n");
        printf("************** 7 退出程序 *******************\n");
        printf("********************************************\n");
        scanf("%d", &function_reader);
        if(1 == function_reader)
        {
            register_reader(ps_book, ps_reader);
            break;
        }
        else if(2 == function_reader)
        {
            search_book_reader(ps_book, ps_reader);
            break;
        }
                
        else if(3 == function_reader)
        {
            borrow_books(ps_book, ps_reader);
            break;
        }
        else if(4 == function_reader)
        {
            return_books(ps_book, ps_reader);
            break;
        }
        else if(5 == function_reader)
        {
            change_password(ps_book, ps_reader);
            break;
            }
        else if(6 == function_reader)
        {
            LogInToTheSystem(ps_book, ps_reader);
            break;
        }

        else if(7 == function_reader)
        {
            free(ps_book);
            ps_book = NULL; 
            free(ps_reader);
            ps_reader = NULL; 
            printf("**********欢迎再次使用**********\n");
            exit(0);
        }
    }
}


void Readers(struct str_book* ps_book, struct str_reader* ps_reader)    //读者登录/注册
{
    while(1)
    {
        printf("*****************************************\n");
        printf("*************请输入数字选择功能**************\n");
        printf("************** 1 注册  ********************\n");
        printf("************** 2 登录  ********************\n");
        printf("*****************************************\n");
        int function_reader = 0;
        scanf("%d", &function_reader);
        if(1 == function_reader)
        {
            register_reader(ps_book, ps_reader);
            break;
        }
        else if(2 == function_reader)
        {
            LogIn_reader(ps_book, ps_reader);
            break;
        }
        else
        {
            printf("输入错误 请重新输入\n");
        }
    }
}

void LogIn_reader(struct str_book* ps_book, struct str_reader* ps_reader)       //读者登录
{
    int password = 0;
    int user_number = 0;
    printf("请输入借阅号-> ");
    scanf("%d", &user_number);
    while(1)
    {
        printf("请输入密码-> ");
        scanf("%d", &password);
        if(password == ps_reader[user_number].reader_passeord)
        {
            ReadersFunctions(ps_book, ps_reader);
            break;
        }
        else
        {
            printf("编号或密码错误 请重新输入\n");
        }
    }

}

void LogInToTheSystem(struct str_book* ps_book, struct str_reader* ps_reader)     //登录系统
{
    int person = 0;
    printf("###### 欢迎使用图书借阅管理系统 #######\n");
    while(1)
    {
        printf("*****************************************\n");
        printf("**************请选择登录方式***************\n");
        printf("*************** 1 管理员 *****************\n");
        printf("*************** 2 读者 *******************\n");
        printf("*****************************************\n");
        scanf("%d", &person);
        if(1 == person)
        {
            Administrator(ps_book, ps_reader);
            break;
        }
        else if(2 == person)
        {
            Readers(ps_book, ps_reader);
            break;
        }
        else
        {
            printf("输入错误 请重新输入\n");
        }
    }
}


int main()
{
    struct str_book* ps_book = (struct str_book*)malloc(sizeof(struct str_book)*DEFAULT_SZ);
    struct str_reader* ps_reader = (struct str_reader*)malloc(sizeof(struct str_reader)*DEFAULT_SZ);
    ps_book->sz_book = 0;
    ps_book->capacity_book = DEFAULT_SZ;
    ps_reader->sz_reader = 0;
    ps_reader->capacity_reader = DEFAULT_SZ;
    ps_reader->borrow_count = 0;
    if(ps_book == NULL)
    {
        perror("main");
        return 0;
    }
    if(ps_reader == NULL)
    {
        perror("main");
        return 0;
    }
    LogInToTheSystem(ps_book, ps_reader);     //登录系统
    free(ps_book);
    ps_book = NULL;
    free(ps_reader);
    ps_reader = NULL;
    return 0;
}
