/*
 * Contracts for the path helpers, proved against kit.h itself by Frama-C/WP
 * (make proof). They cover the POSIX build: kit__path_is_sep is specified for
 * '/' alone, and the _WIN32 branches are not compiled here.
 *
 * Loop invariants have to sit next to their loops, in kit.h. Everything else
 * lives here, so the header carries no more ACSL than the proof needs.
 */

#include <stdbool.h>
#include <stddef.h>
#include <string.h>

/*@ assigns \nothing;
    ensures \result <==> c == '/'; */
static bool kit__path_is_sep(char c);

/* The result points into path, so callers may read it as a string of its own.
 * Saying what \result is computed from, rather than assigns \nothing, keeps
 * WP's pedantic-assigns check quiet for the functions returning a pointer. */
/*@ requires valid_path:    valid_read_string(path);
    assigns \result \from path, path[0 .. strlen(path)];
    ensures same_base:      \base_addr(\result) == \base_addr(path);
    ensures within_path:    0 <= \result - path <= strlen(path);
    ensures valid_result:   valid_read_string(\result);
*/
const char *kit_path_basename(const char *path);

/*@ requires valid_path:    valid_read_string(path);
    assigns \result \from path, path[0 .. strlen(path)];
    ensures same_base:      \base_addr(\result) == \base_addr(path);
    ensures valid_result:   valid_read_string(\result);
*/
const char *kit_path_ext(const char *path);

/* A non-empty buffer always comes back holding a string shorter than itself:
 * that is what lets a caller pass the result on without measuring it first. */
/*@ requires valid_buf:     \valid(buf + (0 .. bufsz - 1));
    requires valid_path:    valid_read_string(path);
    requires separated:     \separated(buf + (0 .. bufsz - 1), path + (0 .. strlen(path)));
    assigns buf[0 .. bufsz - 1];
    assigns \result \from buf;
    ensures returns_buf:    \result == buf;
    ensures terminated:     bufsz > 0 ==> \exists integer i; 0 <= i < bufsz && buf[i] == '\0';
*/
char *kit_path_dirname(const char *path, char *buf, size_t bufsz);

/*@ requires valid_buf:     \valid(buf + (0 .. bufsz - 1));
    requires valid_a:       valid_read_string(a);
    requires valid_b:       valid_read_string(b);
    requires separated_a:   \separated(buf + (0 .. bufsz - 1), a + (0 .. strlen(a)));
    requires separated_b:   \separated(buf + (0 .. bufsz - 1), b + (0 .. strlen(b)));
    assigns buf[0 .. bufsz - 1];
    assigns \result \from buf;
    ensures returns_buf:    \result == buf;
    ensures terminated:     bufsz > 0 ==> \exists integer i; 0 <= i < bufsz && buf[i] == '\0';
*/
char *kit_path_join(char *buf, size_t bufsz, const char *a, const char *b);

/*@ requires valid_path:    valid_read_string(path);
    assigns \nothing;
    ensures \result <==> path[0] == '/';
*/
bool kit_path_is_absolute(const char *path);

#define KIT_IMPLEMENTATION
#include "../../kit.h"
