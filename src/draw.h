/***************************************************************************//**
 * @file    draw.h
 * @brief   パズルピース描画 ヘッダ.
 *//***************************************************************************/
#ifndef DRAW_H_INCLUDED
#define DRAW_H_INCLUDED
#ifdef __cplusplus
extern "C" {
#endif

#include "board.h"
#include <cairo/cairo.h>

#define PIECE_WIDTH     (50)            ///< パズルピース幅
#define PIECE_HEIGHT    PIECE_WIDTH     ///< パズルピース高さ

/// 描画エリア幅
#define DA_WIDTH        (PIECE_WIDTH * BOARD_PIECES_ROW)

/// 描画エリア高さ
#define DA_HEIGHT       (PIECE_HEIGHT * BOARD_PIECES_COLUMN)

void draw_init(void);
void draw_finit(void);
void draw(cairo_t *cr, board_t *board);

#ifdef __cplusplus
}
#endif
#endif // DRAW_H_INCLUDED
