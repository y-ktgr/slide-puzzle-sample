/***************************************************************************//**
 * @file    draw.c
 * @brief   パズルピース描画.
 *//***************************************************************************/
#include "draw.h"
#include <gtk/gtk.h>

#define RECT_WIDTH          (PIECE_WIDTH - 4)   ///< 角丸正方形 幅・高さ
#define RECT_ARC_RADIUS     (4)                 ///< 角丸正方形 角面取り半径
#define RECT_BORDER_WIDTH   (1.0)               ///< 角丸正方形 縁取りの幅

/// パズルピース サーフェイス配列
static cairo_surface_t *surfaces[PIECE_KIND_COUNT];

/**
 * degree → radian 変換
 * @param   deg         degree
 * @retval  radian
 */
static double deg_to_rad(int deg)
{
    return (double)deg * G_PI / 180.0;
}

/**
 * パズルピース描画 サーフェイス初期化
 * @param   index       色Index
 * @param   surface     サーフェイス
 * @retval  None
 */
static void draw_init_surface(int32_t index, cairo_surface_t *surface)
{
    static double fill_colors[PIECE_KIND_COUNT][3] =
    {
        {0.82, 0.83, 0.84},     // 白ピース
        {0.84, 0.22, 0.15},     // 赤ピース
        {0.98, 0.47, 0.20},     // 橙ピース
        {0.98, 0.95, 0.46},     // 黄ピース
        {0.33, 0.68, 0.19},     // 緑ピース
        {0.29, 0.62, 0.96}      // 青ピース
    };

    cairo_t *cr = cairo_create(surface);

    int32_t r, w, x, y;
    r = RECT_ARC_RADIUS;
    w = RECT_WIDTH;
    x = (PIECE_WIDTH - w) / 2;
    y = x;
    cairo_move_to(cr, x, y + r);
    cairo_arc(cr, x + r, y + r, r, deg_to_rad(180), deg_to_rad(270));
    x += w;
    cairo_line_to(cr, x - r, y);
    cairo_arc(cr, x - r, y + r, r, deg_to_rad(270), deg_to_rad(0));
    y += w;
    cairo_line_to(cr, x, y - r);
    cairo_arc(cr, x - r, y - r, r, deg_to_rad(0), deg_to_rad(90));
    x -= w;
    cairo_line_to(cr, x + r, y);
    cairo_arc(cr, x + r, y - r, r, deg_to_rad(90), deg_to_rad(180));
    cairo_close_path(cr);

    double *col = fill_colors[index];
    cairo_set_source_rgb(cr, col[0], col[1], col[2]);
    cairo_fill_preserve(cr);

    cairo_set_line_width(cr, RECT_BORDER_WIDTH);
    cairo_set_source_rgb(cr, 0.1, 0.1, 0.1);
    cairo_stroke(cr);

    cairo_destroy(cr);
}

/**
 * パズルピース描画 初期化
 * @param   None
 * @retval  None
 */
void draw_init(void)
{
    static bool initialized = false;
    if (initialized) return;
    initialized = true;

    for (int32_t i = 0; i < PIECE_KIND_COUNT; i++)
    {
        surfaces[i] = cairo_image_surface_create(
            CAIRO_FORMAT_ARGB32, PIECE_WIDTH, PIECE_HEIGHT);
        draw_init_surface(i, surfaces[i]);
    }
}

/**
 * パズルピース描画 終了処理
 * @param   None
 * @retval  None
 */
void draw_finit(void)
{
    static bool finished = false;
    if (finished) return;
    finished = true;

    for (int32_t i = 0; i < PIECE_KIND_COUNT; i++)
    {
        cairo_surface_destroy(surfaces[i]);
    }
}

/**
 * パズルピース描画 描画実行
 * @param   cr          Cairoハンドラ
 * @param   board       パズルボード
 * @retval  None
 */
void draw(cairo_t *cr, board_t *board)
{
    // パズルピース
    for (int32_t i = 0; i < BOARD_PIECES_ROW; i++)
    {
        for (int32_t j = 0; j < BOARD_PIECES_COLUMN; j++)
        {
            piece_value_t piece = board_get_piece(board, i, j);
            if (piece == PIECE_EMPTY) continue;
            cairo_set_source_surface(
                cr, surfaces[piece - 1], PIECE_WIDTH * j, PIECE_HEIGHT * i);
            cairo_paint(cr);
        }
    }

    // 中央部の矩形
    cairo_set_source_rgb(cr, 1.0, 0.4, 0.6);
    cairo_rectangle(cr,
        PIECE_WIDTH * 1, PIECE_HEIGHT * 1, PIECE_WIDTH * 3, PIECE_HEIGHT * 3);
    cairo_stroke(cr);
}
