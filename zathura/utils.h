/* SPDX-License-Identifier: Zlib */

#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>
#include <gtk/gtk.h>
#include <girara-gtk/types.h>
#include <girara-gtk/internal.h>

#include "document.h"

typedef struct page_offset_s {
  int x;
  int y;
} page_offset_t;

/**
 * This function checks if the file has a valid extension. A extension is
 * evaluated as valid if it matches a supported filetype.
 *
 * @param zathura Zathura object
 * @param path The path to the file
 * @return true if the extension is valid, otherwise false
 */
bool file_valid_extension(zathura_t* zathura, const char* path);

/**
 * build a tree of index elements from the document outline
 *
 * @param session The session
 * @param tree the document index tree
 * @return root list model of ZathuraIndexElement objects
 */
GListModel* document_index_build_model(girara_session_t* session, girara_tree_node_t* tree);

/**
 * Scrolls the document index to the current page
 *
 * @param zathura The zathura instance
 */
void index_scroll_to_current_page(zathura_t* zathura);

/**
 * Calculates the new coordinates based on the rotation and scale level of the
 * document for the given rectangle
 *
 * @param page Page where the rectangle should be
 * @param rectangle The rectangle
 * @return New rectangle
 */
zathura_rectangle_t recalc_rectangle(zathura_page_t* page, zathura_rectangle_t rectangle);

/**
 * Returns the page widget of the page
 *
 * @param zathura The zathura instance
 * @param page The page object
 * @return The page widget of the page
 * @return NULL if an error occurred
 */
GtkWidget* zathura_page_get_widget(zathura_t* zathura, zathura_page_t* page);

GtkWidget* zathura_page_get_widget_by_number(zathura_t* zathura, unsigned int page_number);

/**
 * Set if the search results should be drawn or not
 *
 * @param zathura Zathura instance
 * @param value true if they should be drawn, otherwise false
 */
void document_draw_search_results(zathura_t* zathura, bool value);

/**
 * Create zathura version string
 *
 * @param plugin_manager The plugin manager
 * @param markup Enable markup
 * @return Version string
 */
char* zathura_get_version_string(const zathura_plugin_manager_t* plugin_manager, bool markup);

/**
 * Get a pointer to the GdkClipboard of the current clipboard.
 *
 * @param zathura The zathura instance
 *
 * @return the current GdkClipboard, or NULL
 */
GdkClipboard* get_selection(zathura_t* zathura);

/**
 * Returns the valid zoom value which needs to lie in the interval of zoom_min
 * and zoom_max specified in the girara session
 *
 * @param[in] session The session
 * @param[in] zoom The proposed zoom value
 *
 * @return The corrected zoom value
 */
double zathura_correct_zoom_value(girara_session_t* session, const double zoom);

/**
 * Write a list of 'pages per row to first column' values as a colon separated string.
 *
 * For valid settings list, this is the inverse of parse_first_page_column_list.
 *
 * @param[in] first_page_columns The settings vector
 * @param[in] size The size of the settings vector
 *
 * @return The new settings string
 */
char* write_first_page_column(unsigned int* first_page_columns, unsigned int size);

/**
 * Parse a 'pages per row to first column' settings list.
 *
 * For valid settings list, this is the inverse of write_first_page_column_list.
 *
 * @param[in] first_page_column_list The settings list
 * @param[in] size A cell to return the size of the result, mandatory
 *
 * @return The values from the settings list as a new vector
 */
unsigned int* parse_first_page_column(const char* first_page_column_list, unsigned int* size);

/**
 * Extracts the column the first page should be rendered in from the specified
 * list of settings corresponding to the specified pages per row
 *
 * @param[in] first_page_column_list The settings list
 * @param[in] pages_per_row The current pages per row
 *
 * @return The column the first page should be rendered in
 */
unsigned int find_first_page_column(const char* first_page_column_list, const unsigned int pages_per_row);

/**
 * Cycle the column the first page should be rendered in.
 *
 * @param[in] first_page_column_list The settings list
 * @param[in] pages_per_row The current pages per row
 * @param[in] incr The value added to the current first page column setting
 *
 * @return The new modified settings list
 */
char* increment_first_page_column(const char* first_page_column_list, const unsigned int pages_per_row, int incr);

/**
 * Parse color string and print warning if color cannot be parsed.
 *
 * @param[out] color The color
 * @param[in] str Color string
 *
 * @return True if color string can be parsed, false otherwise.
 */
bool parse_color(GdkRGBA* color, const char* str);

/**
 * Flatten list of overlapping rectangles.
 *
 * @param[in] rectangles A list of rectangles
 *
 * @return List of rectangles
 */
girara_list_t* flatten_rectangles(girara_list_t* rectangles);

/**
 * Search through the document for the latest search item
 *
 * @param zathura The zathura instance
 * @param argument The used argument
 * @param disable_notify If true, don't notify no match found
 *
 * @return true if no error occurred otherwise false
 */
bool search_document(zathura_t* zathura, girara_argument_t* argument, bool disable_notify);

/**
 * Adobe-style "open parameters" carried in the URL fragment of a PDF reference,
 * e.g. "report.pdf#page=2&highlight=72,520,132,152".
 */
typedef struct zathura_pdf_open_fragment_s {
  int page;                      /**< 1-based destination page, 0 if unspecified */
  bool has_highlight;            /**< whether a highlight rectangle was given */
  zathura_rectangle_t highlight; /**< rectangle in page coordinates (top-left origin) */
  bool has_xyz;                  /**< whether an /XYZ scroll destination was given */
  double xyz_left;               /**< left in PDF user space, or -1 if unspecified */
  double xyz_top;                /**< top in PDF user space (origin bottom-left), or -1 if unspecified */
} zathura_pdf_open_fragment_t;

/**
 * Split an Adobe-style "path#page=N&highlight=left,right,top,bottom" argument
 * into its path and its open parameters. Only "page", "highlight" and "xyz"
 * (an "xyz=left,top" scroll destination in PDF user space, either component may
 * be empty) are recognized; other parameters are ignored. A '#' that is not
 * followed by a recognized parameter is treated as part of the file name.
 *
 * @param[in] arg The argument to parse (may be NULL)
 * @param[out] clean_path Newly-allocated path with the fragment removed; the
 *                        caller must free it. Set even when no fragment is
 *                        present (a copy of arg). May be NULL to skip.
 * @param[out] fragment Parsed open parameters. May be NULL to skip.
 * @return true if a recognized page/highlight fragment was present
 */
bool zathura_parse_pdf_open_fragment(const char* arg, char** clean_path, zathura_pdf_open_fragment_t* fragment);

#endif // UTILS_H
