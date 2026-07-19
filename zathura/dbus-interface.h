/* SPDX-License-Identifier: Zlib */

#ifndef DBUS_INTERFACE_H
#define DBUS_INTERFACE_H

#include <stdbool.h>
#include <girara/types.h>
#include <glib-object.h>
#include <sys/types.h>
#include "types.h"

typedef struct zathura_dbus_class_s ZathuraDbusClass;

struct zathura_dbus_s {
  GObject parent;
};

struct zathura_dbus_class_s {
  GObjectClass parent_class;
};

#define ZATHURA_TYPE_DBUS (zathura_dbus_get_type())
#define ZATHURA_DBUS(obj) (G_TYPE_CHECK_INSTANCE_CAST((obj), ZATHURA_TYPE_DBUS, ZathuraDbus))
#define ZATHURA_DBUS_CLASS(obj) (G_TYPE_CHECK_CLASS_CAST((obj), ZATHURA_TYPE_DBUS, ZathuraDbus))
#define ZATHURA_IS_DBUS(obj) (G_TYPE_CHECK_INSTANCE_TYPE((obj), ZATHURA_TYPE_DBUS))
#define ZATHURA_IS_DBUS_CLASS(obj) (G_TYPE_CHECK_CLASS_TYPE((obj), ZATHURA_TYPE_DBUS))
#define ZATHURA_DBUS_GET_CLASS(obj) (G_TYPE_INSTANCE_GET_CLASS((obj), ZATHURA_TYPE_DBUS, ZathuraDbusClass))

GType zathura_dbus_get_type(void);

ZathuraDbus* zathura_dbus_new(zathura_t* zathura);
const char* zathura_dbus_get_name(zathura_t* zathura);

/**
 * Emit the 'Edit' signal on the D-Bus connection.
 *
 * @param zathura Zathura session
 * @param page page
 * @param x x coordinate
 * @param y y coordinate
 */
void zathura_dbus_edit(zathura_t* zathura, unsigned int page, unsigned int x, unsigned int y);

/**
 * Highlight rectangles in a zathura instance that has filename open.
 * input_file, line and column determine the rectangles to display and are
 * passed to SyncTeX.
 *
 * @param filename path of the document
 * @param input_file path of the input file
 * @param line line index (starts at 0)
 * @param column column index (starts at 0)
 * @param hint zathura process ID that has filename open
 */
int zathura_dbus_synctex_position(const char* filename, const char* input_file, int line, int column, pid_t hint);

/**
 * Look for a running zathura instance that already has filename open. If one is
 * found and page is non-negative, navigate it to that (0-based) page. This lets
 * a fresh invocation reuse an existing instance instead of opening another
 * window for the same document.
 *
 * @param filename path of the document
 * @param page 0-based page to navigate to, or a negative value to leave the
 *             existing instance on its current page
 * @param highlight rectangle (page coordinates, top-left origin) to highlight on
 *                  that page, or NULL to only navigate. Requires a non-negative
 *                  page.
 * @param xyz_left /XYZ left in PDF user space to scroll to on that page, or -1 for
 *                 none. Requires a non-negative page and no highlight.
 * @param xyz_top /XYZ top in PDF user space (origin bottom-left) to scroll to, or
 *                -1 for none. Requires a non-negative page and no highlight.
 * @return 1 if an instance already has the document open, 0 if none does, -1 on
 *         error
 */
int zathura_dbus_goto_existing(const char* filename, int page, const zathura_rectangle_t* highlight, double xyz_left,
                               double xyz_top);

#endif
