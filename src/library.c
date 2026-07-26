#include "library.h"

#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void set_error(char *error, size_t error_size, const char *message)
{
    if (error != NULL && error_size > 0U)
    {
        (void)snprintf(error, error_size, "%s", message);
    }
}

static int valid_text(const char *value, size_t capacity)
{
    return value != NULL && value[0] != '\0' && strlen(value) < capacity &&
           strchr(value, '\n') == NULL && strchr(value, '\r') == NULL;
}

static int copy_text(char *destination,
                     size_t capacity,
                     const char *source,
                     const char *field,
                     char *error,
                     size_t error_size)
{
    if (!valid_text(source, capacity))
    {
        char message[160];
        (void)snprintf(message, sizeof(message),
                       "%s must be non-empty and shorter than %zu bytes.", field, capacity);
        set_error(error, error_size, message);
        return 0;
    }
    (void)snprintf(destination, capacity, "%s", source);
    return 1;
}

static int reserve_books(Library *library, size_t required, char *error, size_t error_size)
{
    if (required <= library->book_capacity)
    {
        return 1;
    }
    if (required > SIZE_MAX / sizeof(*library->books))
    {
        set_error(error, error_size, "Book collection is too large.");
        return 0;
    }
    size_t capacity = library->book_capacity == 0U ? 8U : library->book_capacity;
    while (capacity < required)
    {
        if (capacity > SIZE_MAX / 2U)
        {
            capacity = required;
            break;
        }
        capacity *= 2U;
    }
    Book *books = (Book *)realloc(library->books, capacity * sizeof(*library->books));
    if (books == NULL)
    {
        set_error(error, error_size, "Unable to allocate memory for books.");
        return 0;
    }
    library->books = books;
    library->book_capacity = capacity;
    return 1;
}

static int reserve_readers(Library *library, size_t required, char *error, size_t error_size)
{
    if (required <= library->reader_capacity)
    {
        return 1;
    }
    if (required > SIZE_MAX / sizeof(*library->readers))
    {
        set_error(error, error_size, "Reader collection is too large.");
        return 0;
    }
    size_t capacity = library->reader_capacity == 0U ? 8U : library->reader_capacity;
    while (capacity < required)
    {
        if (capacity > SIZE_MAX / 2U)
        {
            capacity = required;
            break;
        }
        capacity *= 2U;
    }
    Reader *readers =
        (Reader *)realloc(library->readers, capacity * sizeof(*library->readers));
    if (readers == NULL)
    {
        set_error(error, error_size, "Unable to allocate memory for readers.");
        return 0;
    }
    library->readers = readers;
    library->reader_capacity = capacity;
    return 1;
}

void library_init(Library *library)
{
    if (library == NULL)
    {
        return;
    }
    memset(library, 0, sizeof(*library));
    library->next_book_id = 1U;
    library->next_reader_id = 1U;
}

void library_destroy(Library *library)
{
    if (library == NULL)
    {
        return;
    }
    free(library->books);
    free(library->readers);
    library_init(library);
}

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
                     size_t error_size)
{
    if (library == NULL)
    {
        set_error(error, error_size, "Library is not initialized.");
        return 0;
    }
    if (copies == 0U)
    {
        set_error(error, error_size, "Copy count must be greater than zero.");
        return 0;
    }
    if (price < 0.0)
    {
        set_error(error, error_size, "Price cannot be negative.");
        return 0;
    }
    if (library->next_book_id == UINT_MAX)
    {
        set_error(error, error_size, "No more book identifiers are available.");
        return 0;
    }

    Book value;
    memset(&value, 0, sizeof(value));
    if (!copy_text(value.title, sizeof(value.title), title, "Title", error, error_size) ||
        !copy_text(value.author, sizeof(value.author), author, "Author", error, error_size) ||
        !copy_text(value.category, sizeof(value.category), category, "Category", error,
                   error_size) ||
        !copy_text(value.publisher, sizeof(value.publisher), publisher, "Publisher", error,
                   error_size) ||
        !copy_text(value.published, sizeof(value.published), published, "Published date", error,
                   error_size))
    {
        return 0;
    }
    if (!reserve_books(library, library->book_count + 1U, error, error_size))
    {
        return 0;
    }

    value.id = library->next_book_id++;
    value.total_copies = copies;
    value.available_copies = copies;
    value.price = price;
    library->books[library->book_count++] = value;
    if (book_id != NULL)
    {
        *book_id = value.id;
    }
    return 1;
}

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
                        size_t error_size)
{
    Book *book = library_find_book(library, book_id);
    if (book == NULL)
    {
        set_error(error, error_size, "Book was not found.");
        return 0;
    }
    const unsigned int checked_out = book->total_copies - book->available_copies;
    if (total_copies < checked_out || total_copies == 0U)
    {
        set_error(error, error_size,
                  "Total copies cannot be below the number currently checked out.");
        return 0;
    }
    if (price < 0.0)
    {
        set_error(error, error_size, "Price cannot be negative.");
        return 0;
    }

    Book updated = *book;
    if (!copy_text(updated.title, sizeof(updated.title), title, "Title", error, error_size) ||
        !copy_text(updated.author, sizeof(updated.author), author, "Author", error, error_size) ||
        !copy_text(updated.category, sizeof(updated.category), category, "Category", error,
                   error_size) ||
        !copy_text(updated.publisher, sizeof(updated.publisher), publisher, "Publisher", error,
                   error_size) ||
        !copy_text(updated.published, sizeof(updated.published), published, "Published date",
                   error, error_size))
    {
        return 0;
    }
    updated.total_copies = total_copies;
    updated.available_copies = total_copies - checked_out;
    updated.price = price;
    *book = updated;
    return 1;
}

int library_remove_book(Library *library,
                        unsigned int book_id,
                        char *error,
                        size_t error_size)
{
    if (library == NULL)
    {
        set_error(error, error_size, "Library is not initialized.");
        return 0;
    }
    for (size_t index = 0; index < library->book_count; ++index)
    {
        if (library->books[index].id == book_id)
        {
            if (library->books[index].available_copies != library->books[index].total_copies)
            {
                set_error(error, error_size, "Cannot remove a book that is checked out.");
                return 0;
            }
            if (index + 1U < library->book_count)
            {
                memmove(&library->books[index], &library->books[index + 1U],
                        (library->book_count - index - 1U) * sizeof(*library->books));
            }
            --library->book_count;
            return 1;
        }
    }
    set_error(error, error_size, "Book was not found.");
    return 0;
}

Book *library_find_book(Library *library, unsigned int book_id)
{
    if (library == NULL)
    {
        return NULL;
    }
    for (size_t index = 0; index < library->book_count; ++index)
    {
        if (library->books[index].id == book_id)
        {
            return &library->books[index];
        }
    }
    return NULL;
}

const Book *library_find_book_const(const Library *library, unsigned int book_id)
{
    return library_find_book((Library *)library, book_id);
}

int library_register_reader(Library *library,
                            const char *name,
                            const char *password,
                            unsigned int *reader_id,
                            char *error,
                            size_t error_size)
{
    if (library == NULL)
    {
        set_error(error, error_size, "Library is not initialized.");
        return 0;
    }
    if (library->next_reader_id == UINT_MAX)
    {
        set_error(error, error_size, "No more reader identifiers are available.");
        return 0;
    }

    Reader value;
    memset(&value, 0, sizeof(value));
    if (!copy_text(value.name, sizeof(value.name), name, "Reader name", error, error_size) ||
        !copy_text(value.password, sizeof(value.password), password, "Password", error,
                   error_size))
    {
        return 0;
    }
    if (!reserve_readers(library, library->reader_count + 1U, error, error_size))
    {
        return 0;
    }

    value.id = library->next_reader_id++;
    library->readers[library->reader_count++] = value;
    if (reader_id != NULL)
    {
        *reader_id = value.id;
    }
    return 1;
}

int library_update_reader(Library *library,
                          unsigned int reader_id,
                          const char *name,
                          const char *password,
                          char *error,
                          size_t error_size)
{
    Reader *reader = library_find_reader(library, reader_id);
    if (reader == NULL)
    {
        set_error(error, error_size, "Reader was not found.");
        return 0;
    }
    Reader updated = *reader;
    if (!copy_text(updated.name, sizeof(updated.name), name, "Reader name", error, error_size) ||
        !copy_text(updated.password, sizeof(updated.password), password, "Password", error,
                   error_size))
    {
        return 0;
    }
    *reader = updated;
    return 1;
}

int library_remove_reader(Library *library,
                          unsigned int reader_id,
                          char *error,
                          size_t error_size)
{
    if (library == NULL)
    {
        set_error(error, error_size, "Library is not initialized.");
        return 0;
    }
    for (size_t index = 0; index < library->reader_count; ++index)
    {
        if (library->readers[index].id == reader_id)
        {
            if (library->readers[index].borrowed_book_id != 0U)
            {
                set_error(error, error_size, "Cannot remove a reader with an active loan.");
                return 0;
            }
            if (index + 1U < library->reader_count)
            {
                memmove(&library->readers[index], &library->readers[index + 1U],
                        (library->reader_count - index - 1U) * sizeof(*library->readers));
            }
            --library->reader_count;
            return 1;
        }
    }
    set_error(error, error_size, "Reader was not found.");
    return 0;
}

Reader *library_find_reader(Library *library, unsigned int reader_id)
{
    if (library == NULL)
    {
        return NULL;
    }
    for (size_t index = 0; index < library->reader_count; ++index)
    {
        if (library->readers[index].id == reader_id)
        {
            return &library->readers[index];
        }
    }
    return NULL;
}

const Reader *library_find_reader_const(const Library *library, unsigned int reader_id)
{
    return library_find_reader((Library *)library, reader_id);
}

int library_authenticate_reader(const Library *library,
                                unsigned int reader_id,
                                const char *password)
{
    const Reader *reader = library_find_reader_const(library, reader_id);
    return reader != NULL && password != NULL && strcmp(reader->password, password) == 0;
}

int library_borrow_book(Library *library,
                        unsigned int reader_id,
                        unsigned int book_id,
                        char *error,
                        size_t error_size)
{
    Reader *reader = library_find_reader(library, reader_id);
    Book *book = library_find_book(library, book_id);
    if (reader == NULL)
    {
        set_error(error, error_size, "Reader was not found.");
        return 0;
    }
    if (book == NULL)
    {
        set_error(error, error_size, "Book was not found.");
        return 0;
    }
    if (reader->borrowed_book_id != 0U)
    {
        set_error(error, error_size, "Reader has reached the one-book borrowing limit.");
        return 0;
    }
    if (book->available_copies == 0U)
    {
        set_error(error, error_size, "No copy is currently available.");
        return 0;
    }

    --book->available_copies;
    reader->borrowed_book_id = book_id;
    return 1;
}

int library_return_book(Library *library,
                        unsigned int reader_id,
                        unsigned int elapsed_days,
                        double *fee,
                        char *error,
                        size_t error_size)
{
    Reader *reader = library_find_reader(library, reader_id);
    if (reader == NULL)
    {
        set_error(error, error_size, "Reader was not found.");
        return 0;
    }
    if (reader->borrowed_book_id == 0U)
    {
        set_error(error, error_size, "Reader has no active loan.");
        return 0;
    }
    Book *book = library_find_book(library, reader->borrowed_book_id);
    if (book == NULL || book->available_copies >= book->total_copies)
    {
        set_error(error, error_size, "Loan data is inconsistent.");
        return 0;
    }

    ++book->available_copies;
    reader->borrowed_book_id = 0U;
    if (fee != NULL)
    {
        const unsigned int overdue_days =
            elapsed_days > LIBRARY_LOAN_DAYS ? elapsed_days - LIBRARY_LOAN_DAYS : 0U;
        *fee = (double)overdue_days * LIBRARY_OVERDUE_FEE_PER_DAY;
    }
    return 1;
}
