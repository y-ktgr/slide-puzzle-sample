/***************************************************************************//**
 * @file    board.h
 * @brief   パズルボード ヘッダ.
 *//***************************************************************************/
#ifndef BOARD_H_INCLUDED
#define BOARD_H_INCLUDED
#ifdef __cplusplus
extern "C" {
#endif

#include "stdinc.h"
#include "piece_def.h"

#define BOARD_PIECES_ROW        (5)     ///< パズルボードのピース数(縦)
#define BOARD_PIECES_COLUMN     (5)     ///< パズルボードのピース数(横)

#define TAGET_OFFSET_ROW        (1)     ///< パズルボード中央部のオフセット(縦)
#define TAGET_OFFSET_COLUMN     (1)     ///< パズルボード中央部のオフセット(横)
#define TAGET_PIECES_ROW        (3)     ///< パズルボード中央部のピース数(縦)
#define TAGET_PIECES_COLUMN     (3)     ///< パズルボード中央部のピース数(横)

/**
 * スライド方向値型
 */
typedef enum
{
    SLIDE_DIR_UP = 0,       ///< 上 スライド方向
    SLIDE_DIR_DOWN,         ///< 下 スライド方向
    SLIDE_DIR_LEFT,         ///< 左 スライド方向
    SLIDE_DIR_RIGHT         ///< 右 スライド方向
} slide_dir_value_t;

/// パズルボード型
typedef struct _board_t board_t;

bool board_create(board_t **p_board);
void board_delete(board_t **p_board);
void board_piece_alignment(board_t *board);
void board_piece_shuffle(board_t *board);
piece_value_t board_get_piece(board_t *board, int32_t row, int32_t column);
bool board_compare(board_t *b1, board_t *b2);
bool board_slide_piece(board_t *board, slide_dir_value_t dir);

#ifdef __cplusplus
}
#endif
#endif // BOARD_H_INCLUDED
