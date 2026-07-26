#include "library.h"

#include <assert.h>
#include <math.h>
#include <string.h>

int main(void)
{
    Library library;
    library_init(&library);
    char error[192] = {0};

    unsigned int book_id = 0U;
    assert(library_add_book(&library, "The C Programming Language", "Kernighan and Ritchie",
                            "Programming", "Prentice Hall", "1988", 2U, 42.0, &book_id, error,
                            sizeof(error)));
    assert(book_id == 1U);
    assert(!library_add_book(&library, "", "Author", "Category", "Publisher", "2026", 1U,
                             1.0, NULL, error, sizeof(error)));

    unsigned int reader_id = 0U;
    assert(library_register_reader(&library, "Alice", "correct horse", &reader_id, error,
                                   sizeof(error)));
    assert(library_authenticate_reader(&library, reader_id, "correct horse"));
    assert(!library_authenticate_reader(&library, reader_id, "wrong"));

    assert(library_borrow_book(&library, reader_id, book_id, error, sizeof(error)));
    assert(library_find_book(&library, book_id)->available_copies == 1U);
    assert(!library_borrow_book(&library, reader_id, book_id, error, sizeof(error)));
    assert(!library_remove_book(&library, book_id, error, sizeof(error)));
    assert(!library_remove_reader(&library, reader_id, error, sizeof(error)));

    double fee = -1.0;
    assert(library_return_book(&library, reader_id, 20U, &fee, error, sizeof(error)));
    assert(fabs(fee - 0.5) < 0.000001);
    assert(library_find_book(&library, book_id)->available_copies == 2U);
    assert(!library_return_book(&library, reader_id, 1U, &fee, error, sizeof(error)));

    assert(library_update_book(&library, book_id, "K&R C", "Kernighan and Ritchie",
                               "Programming", "Prentice Hall", "1988", 3U, 40.0, error,
                               sizeof(error)));
    assert(strcmp(library_find_book(&library, book_id)->title, "K&R C") == 0);
    assert(library_remove_reader(&library, reader_id, error, sizeof(error)));
    assert(library_remove_book(&library, book_id, error, sizeof(error)));
    assert(library.book_count == 0U);
    assert(library.reader_count == 0U);

    library_destroy(&library);
    return 0;
}
