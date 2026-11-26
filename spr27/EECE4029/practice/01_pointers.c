/* 01_pointers.c - C warm-up: strings, pointers, structs, malloc/free, function pointers.
 *
 * Trains: the foundation for every homework (the syllabus never says "C", but Unix
 * system programming and kernel modules require it).
 *
 * Rules: no AI, no copying from the web. Use `man 3 malloc`, K&R, or Beej's Guide to C.
 * Build & test:   make 01_pointers && ./01_pointers
 * Memory check:   make asan && ./01_pointers.asan      (must report no leaks / errors)
 *
 * NOTE: these files were written without a C compiler on the author's machine;
 * your first build in the Linux VM is the real check.
 */
#include <stdlib.h>
#include <string.h>
#include "check.h"

/* ---- Part 1: strings ---------------------------------------------------- */

/* Return the number of characters before the terminating '\0'.
 * Do NOT call strlen(). */
size_t my_strlen(const char *s)
{
    /* TODO */
    (void)s;
    return 0;
}

/* Reverse the string in place: "abc" -> "cba". Must work for "" and "a". */
void reverse_in_place(char *s)
{
    /* TODO: two indices (or two pointers) walking toward each other */
    (void)s;
}

/* Return a NEW heap string "a b" (a, one space, b). Caller frees it.
 * Return NULL if malloc fails. Think about the size you need: include the '\0'! */
char *join_words(const char *a, const char *b)
{
    /* TODO */
    (void)a; (void)b;
    return NULL;
}

/* ---- Part 2: a singly linked list -------------------------------------- */

struct node {
    int val;
    struct node *next;
};

/* Allocate a node holding v, put it in front of head, return the new head.
 * On malloc failure return the old head unchanged. */
struct node *push_front(struct node *head, int v)
{
    /* TODO: careful with sizeof - you want the size of the struct, not of a pointer */
    (void)v;
    return head;
}

/* Sum of all values (0 for the empty list). */
int list_sum(const struct node *head)
{
    /* TODO */
    (void)head;
    return 0;
}

/* Reverse the list by relinking nodes (no new allocations). Return new head. */
struct node *reverse_list(struct node *head)
{
    /* TODO: three pointers: prev, cur, next */
    return head;
}

/* Free every node. Must be leak-free under ASan. */
void free_list(struct node *head)
{
    /* TODO: don't read cur->next after free(cur)! */
    (void)head;
}

/* ---- Part 3: function pointers (the kernel's file_operations is a struct of these) ---- */

/* Replace each arr[i] with f(arr[i]). */
void apply(int *arr, size_t n, int (*f)(int))
{
    /* TODO */
    (void)arr; (void)n; (void)f;
}

/* ======================= tests - do not edit below ======================= */

static int square(int x) { return x * x; }

int main(void)
{
    CHECK(my_strlen("") == 0, "my_strlen empty");
    CHECK(my_strlen("kernel") == 6, "my_strlen \"kernel\"");

    char s1[] = "abcde", s2[] = "", s3[] = "x", s4[] = "abcd";
    reverse_in_place(s1); reverse_in_place(s2); reverse_in_place(s3); reverse_in_place(s4);
    CHECK(strcmp(s1, "edcba") == 0, "reverse odd length");
    CHECK(strcmp(s2, "") == 0, "reverse empty");
    CHECK(strcmp(s3, "x") == 0, "reverse single char");
    CHECK(strcmp(s4, "dcba") == 0, "reverse even length");

    char *j = join_words("page", "fault");
    CHECK(j != NULL && strcmp(j, "page fault") == 0, "join_words");
    free(j);

    struct node *head = NULL;
    for (int i = 1; i <= 5; i++) head = push_front(head, i);   /* list: 5 4 3 2 1 */
    CHECK(head != NULL && head->val == 5, "push_front puts newest first");
    CHECK(list_sum(head) == 15, "list_sum");
    head = reverse_list(head);                                   /* list: 1 2 3 4 5 */
    CHECK(head != NULL && head->val == 1, "reverse_list new head");
    int ok = 1, expect = 1;
    for (struct node *p = head; p; p = p->next) ok &= (p->val == expect++);
    CHECK(ok && expect == 6, "reverse_list order 1..5");
    CHECK(list_sum(NULL) == 0, "list_sum empty");
    free_list(head);

    int arr[] = {1, 2, 3, 4};
    apply(arr, 4, square);
    CHECK(arr[0] == 1 && arr[1] == 4 && arr[2] == 9 && arr[3] == 16, "apply(square)");

    return check_summary("01_pointers");
}
