/* SPDX-License-Identifier: Zlib */

#include "utils.h"

static void test_file_valid_extension(void) {
  g_assert_false(file_valid_extension(NULL, NULL));
  g_assert_false(file_valid_extension((void*)0xDEAD, NULL));
  g_assert_false(file_valid_extension(NULL, "pdf"));
}

static void test_first_page_column(void) {
  g_assert_true(find_first_page_column("1:2", 1) == 1);
  g_assert_true(find_first_page_column("1:2", 2) == 2);
  g_assert_true(find_first_page_column("1:2", 3) == 2);
  g_assert_true(find_first_page_column("2", 1) == 1);
  g_assert_true(find_first_page_column("2", 2) == 2);
  g_assert_true(find_first_page_column("3:1:2", 1) == 1);
  g_assert_true(find_first_page_column("3:1:2", 2) == 1);
  g_assert_true(find_first_page_column("3:1:2", 7) == 2);
}

static void test_parse_pdf_open_fragment(void) {
  char* path                        = NULL;
  zathura_pdf_open_fragment_t frag  = {0, false, {0, 0, 0, 0}, false, -1, -1};

  /* no fragment */
  g_assert_false(zathura_parse_pdf_open_fragment("report.pdf", &path, &frag));
  g_assert_cmpstr(path, ==, "report.pdf");
  g_assert_cmpint(frag.page, ==, 0);
  g_assert_false(frag.has_highlight);
  g_free(path);

  /* page only */
  g_assert_true(zathura_parse_pdf_open_fragment("report.pdf#page=2", &path, &frag));
  g_assert_cmpstr(path, ==, "report.pdf");
  g_assert_cmpint(frag.page, ==, 2);
  g_assert_false(frag.has_highlight);
  g_free(path);

  /* page and highlight (Adobe order: left, right, top, bottom) */
  g_assert_true(zathura_parse_pdf_open_fragment("report.pdf#page=9&highlight=54,559,411,449", &path, &frag));
  g_assert_cmpstr(path, ==, "report.pdf");
  g_assert_cmpint(frag.page, ==, 9);
  g_assert_true(frag.has_highlight);
  g_assert_cmpfloat(frag.highlight.x1, ==, 54);  /* left */
  g_assert_cmpfloat(frag.highlight.x2, ==, 559); /* right */
  g_assert_cmpfloat(frag.highlight.y1, ==, 411); /* top */
  g_assert_cmpfloat(frag.highlight.y2, ==, 449); /* bottom */
  g_free(path);

  /* a '#' that is not an open-parameter fragment stays part of the file name */
  g_assert_false(zathura_parse_pdf_open_fragment("my#notes.pdf", &path, &frag));
  g_assert_cmpstr(path, ==, "my#notes.pdf");
  g_free(path);

  /* incomplete highlight is ignored, page still parsed */
  g_assert_true(zathura_parse_pdf_open_fragment("a.pdf#page=3&highlight=1,2,3", &path, &frag));
  g_assert_cmpint(frag.page, ==, 3);
  g_assert_false(frag.has_highlight);
  g_free(path);

  /* page and /XYZ scroll destination (PDF user space, origin bottom-left) */
  g_assert_true(zathura_parse_pdf_open_fragment("a.pdf#page=4&xyz=72,540", &path, &frag));
  g_assert_cmpstr(path, ==, "a.pdf");
  g_assert_cmpint(frag.page, ==, 4);
  g_assert_true(frag.has_xyz);
  g_assert_cmpfloat(frag.xyz_left, ==, 72);
  g_assert_cmpfloat(frag.xyz_top, ==, 540);
  g_free(path);

  /* a missing /XYZ component leaves that axis unspecified (-1) */
  g_assert_true(zathura_parse_pdf_open_fragment("a.pdf#xyz=,540", &path, &frag));
  g_assert_true(frag.has_xyz);
  g_assert_cmpfloat(frag.xyz_left, ==, -1);
  g_assert_cmpfloat(frag.xyz_top, ==, 540);
  g_free(path);

  /* an empty /XYZ is not treated as a destination */
  g_assert_false(zathura_parse_pdf_open_fragment("a.pdf#xyz=,", &path, &frag));
  g_assert_false(frag.has_xyz);
  g_free(path);
}

int main(int argc, char* argv[]) {
  g_test_init(&argc, &argv, NULL);
  g_test_add_func("/utils/file_valid_extension", test_file_valid_extension);
  g_test_add_func("/utils/first_page_column", test_first_page_column);
  g_test_add_func("/utils/parse_pdf_open_fragment", test_parse_pdf_open_fragment);
  return g_test_run();
}
