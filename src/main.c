#include "library.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INPUT_SIZE 256

static int read_line(const char *prompt, char *buffer, size_t size)
{
    if (prompt != NULL)
    {
        (void)printf("%s", prompt);
    }
    if (fgets(buffer, (int)size, stdin) == NULL)
    {
        return 0;
    }
    const size_t length = strlen(buffer);
    if (length > 0U && buffer[length - 1U] == '\n')
    {
        buffer[length - 1U] = '\0';
        return 1;
    }
    if (feof(stdin))
    {
        return 1;
    }
    int character = 0;
    while ((character = getchar()) != '\n' && character != EOF)
    {
    }
    (void)fprintf(stderr, "Input is too long. / 输入过长。\n");
    return -1;
}

static int parse_unsigned(const char *text, unsigned int *value)
{
    char *end = NULL;
    errno = 0;
    const unsigned long parsed = strtoul(text, &end, 10);
    if (errno != 0 || end == text || *end != '\0' || parsed > 0xFFFFFFFFUL)
    {
        return 0;
    }
    *value = (unsigned int)parsed;
    return 1;
}

static int parse_double(const char *text, double *value)
{
    char *end = NULL;
    errno = 0;
    const double parsed = strtod(text, &end);
    if (errno != 0 || end == text || *end != '\0')
    {
        return 0;
    }
    *value = parsed;
    return 1;
}

static int prompt_unsigned(const char *prompt, unsigned int *value)
{
    char input[INPUT_SIZE];
    return read_line(prompt, input, sizeof(input)) == 1 && parse_unsigned(input, value);
}

static int prompt_double(const char *prompt, double *value)
{
    char input[INPUT_SIZE];
    return read_line(prompt, input, sizeof(input)) == 1 && parse_double(input, value);
}

static void list_books(const Library *library)
{
    (void)printf("\nID   Available/Total   Price      Title | Author | Category\n");
    for (size_t index = 0; index < library->book_count; ++index)
    {
        const Book *book = &library->books[index];
        (void)printf("%-4u %-9u/%-7u %8.2f   %s | %s | %s\n", book->id,
                     book->available_copies, book->total_copies, book->price, book->title,
                     book->author, book->category);
    }
}

static void list_readers(const Library *library)
{
    (void)printf("\nID   Name                         Borrowed book\n");
    for (size_t index = 0; index < library->reader_count; ++index)
    {
        const Reader *reader = &library->readers[index];
        (void)printf("%-4u %-28s ", reader->id, reader->name);
        if (reader->borrowed_book_id == 0U)
        {
            (void)printf("-\n");
        }
        else
        {
            (void)printf("%u\n", reader->borrowed_book_id);
        }
    }
}

static void add_book_interactive(Library *library)
{
    char title[INPUT_SIZE];
    char author[INPUT_SIZE];
    char category[INPUT_SIZE];
    char publisher[INPUT_SIZE];
    char published[INPUT_SIZE];
    unsigned int copies = 0U;
    double price = 0.0;
    if (read_line("Title / 书名: ", title, sizeof(title)) != 1 ||
        read_line("Author / 作者: ", author, sizeof(author)) != 1 ||
        read_line("Category / 分类: ", category, sizeof(category)) != 1 ||
        read_line("Publisher / 出版社: ", publisher, sizeof(publisher)) != 1 ||
        read_line("Published date / 出版日期: ", published, sizeof(published)) != 1 ||
        !prompt_unsigned("Copies / 馆藏数量: ", &copies) ||
        !prompt_double("Price / 价格: ", &price))
    {
        (void)fprintf(stderr, "Invalid input. / 输入无效。\n");
        return;
    }
    char error[192];
    unsigned int id = 0U;
    if (!library_add_book(library, title, author, category, publisher, published, copies, price,
                          &id, error, sizeof(error)))
    {
        (void)fprintf(stderr, "Add failed / 添加失败: %s\n", error);
        return;
    }
    (void)printf("Added book ID %u. / 已添加图书，编号 %u。\n", id, id);
}

static void register_reader_interactive(Library *library)
{
    char name[INPUT_SIZE];
    char password[INPUT_SIZE];
    if (read_line("Name / 姓名: ", name, sizeof(name)) != 1 ||
        read_line("Password / 密码: ", password, sizeof(password)) != 1)
    {
        (void)fprintf(stderr, "Invalid input. / 输入无效。\n");
        return;
    }
    char error[192];
    unsigned int id = 0U;
    if (!library_register_reader(library, name, password, &id, error, sizeof(error)))
    {
        (void)fprintf(stderr, "Registration failed / 注册失败: %s\n", error);
        return;
    }
    (void)printf("Reader ID: %u / 借阅号：%u\n", id, id);
}

static void administrator_menu(Library *library)
{
    char password[INPUT_SIZE];
    if (read_line("Administrator password / 管理员密码: ", password, sizeof(password)) != 1 ||
        strcmp(password, "admin") != 0)
    {
        (void)fprintf(stderr, "Authentication failed. / 认证失败。\n");
        return;
    }

    for (;;)
    {
        (void)printf("\nAdministrator / 管理员\n"
                     "1 List books  2 Add book  3 Remove book  4 List readers  "
                     "5 Register reader  6 Remove reader  0 Back\n");
        unsigned int choice = 0U;
        if (!prompt_unsigned("> ", &choice))
        {
            return;
        }
        char error[192];
        if (choice == 0U)
        {
            return;
        }
        if (choice == 1U)
        {
            list_books(library);
        }
        else if (choice == 2U)
        {
            add_book_interactive(library);
        }
        else if (choice == 3U)
        {
            unsigned int id = 0U;
            if (!prompt_unsigned("Book ID / 图书编号: ", &id) ||
                !library_remove_book(library, id, error, sizeof(error)))
            {
                (void)fprintf(stderr, "Remove failed / 删除失败: %s\n",
                              error[0] == '\0' ? "invalid ID" : error);
            }
        }
        else if (choice == 4U)
        {
            list_readers(library);
        }
        else if (choice == 5U)
        {
            register_reader_interactive(library);
        }
        else if (choice == 6U)
        {
            unsigned int id = 0U;
            if (!prompt_unsigned("Reader ID / 借阅号: ", &id) ||
                !library_remove_reader(library, id, error, sizeof(error)))
            {
                (void)fprintf(stderr, "Remove failed / 删除失败: %s\n",
                              error[0] == '\0' ? "invalid ID" : error);
            }
        }
    }
}

static void authenticated_reader_menu(Library *library, unsigned int reader_id)
{
    for (;;)
    {
        (void)printf("\nReader / 读者\n"
                     "1 List books  2 Borrow  3 Return  4 Change password  0 Back\n");
        unsigned int choice = 0U;
        if (!prompt_unsigned("> ", &choice))
        {
            return;
        }
        if (choice == 0U)
        {
            return;
        }
        if (choice == 1U)
        {
            list_books(library);
            continue;
        }

        char error[192] = {0};
        if (choice == 2U)
        {
            unsigned int book_id = 0U;
            if (!prompt_unsigned("Book ID / 图书编号: ", &book_id) ||
                !library_borrow_book(library, reader_id, book_id, error, sizeof(error)))
            {
                (void)fprintf(stderr, "Borrow failed / 借阅失败: %s\n",
                              error[0] == '\0' ? "invalid ID" : error);
            }
            else
            {
                (void)printf("Borrowed successfully. / 借阅成功。\n");
            }
        }
        else if (choice == 3U)
        {
            unsigned int days = 0U;
            double fee = 0.0;
            if (!prompt_unsigned("Elapsed days / 已借天数: ", &days) ||
                !library_return_book(library, reader_id, days, &fee, error, sizeof(error)))
            {
                (void)fprintf(stderr, "Return failed / 归还失败: %s\n",
                              error[0] == '\0' ? "invalid day count" : error);
            }
            else
            {
                (void)printf("Returned. Overdue fee: %.2f / 归还成功，逾期费用：%.2f\n", fee,
                             fee);
            }
        }
        else if (choice == 4U)
        {
            const Reader *reader = library_find_reader_const(library, reader_id);
            char password[INPUT_SIZE];
            if (reader == NULL ||
                read_line("New password / 新密码: ", password, sizeof(password)) != 1 ||
                !library_update_reader(library, reader_id, reader->name, password, error,
                                       sizeof(error)))
            {
                (void)fprintf(stderr, "Update failed / 修改失败: %s\n", error);
            }
        }
    }
}

static void reader_menu(Library *library)
{
    (void)printf("\n1 Register  2 Login  0 Back / 1 注册  2 登录  0 返回\n");
    unsigned int choice = 0U;
    if (!prompt_unsigned("> ", &choice) || choice == 0U)
    {
        return;
    }
    if (choice == 1U)
    {
        register_reader_interactive(library);
        return;
    }
    if (choice == 2U)
    {
        unsigned int id = 0U;
        char password[INPUT_SIZE];
        if (!prompt_unsigned("Reader ID / 借阅号: ", &id) ||
            read_line("Password / 密码: ", password, sizeof(password)) != 1 ||
            !library_authenticate_reader(library, id, password))
        {
            (void)fprintf(stderr, "Authentication failed. / 认证失败。\n");
            return;
        }
        authenticated_reader_menu(library, id);
    }
}

int main(void)
{
    Library library;
    library_init(&library);

    for (;;)
    {
        (void)printf("\nLibrary Management System / 图书借阅管理系统\n"
                     "1 Administrator  2 Reader  0 Quit / 1 管理员  2 读者  0 退出\n");
        unsigned int choice = 0U;
        if (!prompt_unsigned("> ", &choice) || choice == 0U)
        {
            break;
        }
        if (choice == 1U)
        {
            administrator_menu(&library);
        }
        else if (choice == 2U)
        {
            reader_menu(&library);
        }
    }

    library_destroy(&library);
    return EXIT_SUCCESS;
}
