#ifndef LIBRARY_H
#define LIBRARY_H

#include <stddef.h>

#define LIBRARY_TEXT_MAX 96
#define LIBRARY_PASSWORD_MAX 64
#define LIBRARY_BORROW_LIMIT 1U
#define LIBRARY_LOAN_DAYS 15U
#define LIBRARY_OVERDUE_FEE_PER_DAY 0.10

typedef struct
{
    unsigned int id;
    char title[LIBRARY_TEXT_MAX];
    char author[LIBRARY_TEXT_MAX];
    char category[LIBRARY_TEXT_MAX];
    char publisher[LIBRARY_TEXT_MAX];
    char published[LIBRARY_TEXT_MAX];
    unsigned int total_copies;
    unsigned int available_copies;
    double price;
} Book;

typedef struct
{
    unsigned int id;
    char name[LIBRARY_TEXT_MAX];
    char password[LIBRARY_PASSWORD_MAX];
    unsigned int borrowed_book_id;
} Reader;

typedef struct
{
    Book *books;
    size_t book_count;
    size_t book_capacity;
    Reader *readers;
    size_t reader_count;
    size_t reader_capacity;
    unsigned int next_book_id;
    unsigned int next_reader_id;
} Library;

void library_init(Library *library);
void library_destroy(Library *library);

int library_add_book(Library *library,
                     const char *title,
                     const char *author,
                     const char *category,
                     const char *publisher,
                     const char *published,
                     unsigned int copies,
                     double price,
                     unsigned int *book_id,
                     char *error,
                     size_t error_size);
int library_update_book(Library *library,
                        unsigned int book_id,
                        const char *title,
                        const char *author,
                        const char *category,
                        const char *publisher,
                        const char *published,
                        unsigned int total_copies,
                        double price,
                        char *error,
                        size_t error_size);
int library_remove_book(Library *library,
                        unsigned int book_id,
                        char *error,
                        size_t error_size);
Book *library_find_book(Library *library, unsigned int book_id);
const Book *library_find_book_const(const Library *library, unsigned int book_id);

int library_register_reader(Library *library,
                            const char *name,
                            const char *password,
                            unsigned int *reader_id,
                            char *error,
                            size_t error_size);
int library_update_reader(Library *library,
                          unsigned int reader_id,
                          const char *name,
                          const char *password,
                          char *error,
                          size_t error_size);
int library_remove_reader(Library *library,
                          unsigned int reader_id,
                          char *error,
                          size_t error_size);
Reader *library_find_reader(Library *library, unsigned int reader_id);
const Reader *library_find_reader_const(const Library *library, unsigned int reader_id);
int library_authenticate_reader(const Library *library,
                                unsigned int reader_id,
                                const char *password);

int library_borrow_book(Library *library,
                        unsigned int reader_id,
                        unsigned int book_id,
                        char *error,
                        size_t error_size);
int library_return_book(Library *library,
                        unsigned int reader_id,
                        unsigned int elapsed_days,
                        double *fee,
                        char *error,
                        size_t error_size);

#endif
