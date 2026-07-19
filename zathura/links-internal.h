/* SPDX-License-Identifier: Zlib */

#ifndef ZATHURA_LINKS_INTERNAL_H
#define ZATHURA_LINKS_INTERNAL_H

#include "links.h"

#include <gtk/gtk.h>

/**
 * Evaluate link
 *
 * @param zathura Zathura instance
 * @param link The link
 */
void zathura_link_evaluate(zathura_t* zathura, zathura_link_t* link);

/**
 * Display a link using girara_notify
 *
 * @param zathura Zathura instance
 * @param link The link
 */
void zathura_link_display(zathura_t* zathura, zathura_link_t* link);

/**
 * Copy a link into the clipboard using and display it using girara_notify
 *
 * @param zathura Zathura instance
 * @param link The link
 * @param selection target clipboard
 */
void zathura_link_copy(zathura_t* zathura, zathura_link_t* link, GdkClipboard* selection);

/**
 * Jump to an /XYZ destination: navigate to a page and scroll so the given point
 * is at the top-left of the viewport. Used for GoToR /XYZ links whose target is
 * a separate document (opened fresh or reused via D-Bus).
 *
 * @param zathura Zathura instance
 * @param page_number 0-based page to navigate to
 * @param left left coordinate in PDF user space, or -1 to leave the horizontal
 *             position unchanged (auto)
 * @param top top coordinate in PDF user space (origin bottom-left), or -1 to
 *            leave the vertical position unchanged (auto)
 */
void zathura_jump_to_xyz(zathura_t* zathura, unsigned int page_number, double left, double top);

#endif