/***************************************************************************//**
 * @file    board.c
 * @brief   パズルボード.
 *//***************************************************************************/
#include <stdlib.h>
#include "board.h"
#include "dice.h"

/// パズルボード型
struct _board_t
{
    /// パズルピース配列
    piece_value_t pieces[BOARD_PIECES_ROW][BOARD_PIECES_COLUMN];
};

/**
 * パズルボード ピース初期化
 * @param   board       パズルボード
 * @retval  None
 */
static void board_piece_init(board_t *board)
{
    for (int32_t i = 0; i < BOARD_PIECES_ROW; i++)
    {
        for (int32_t j = 0; j < BOARD_PIECES_COLUMN; j++)
        {
            board->pieces[i][j] = PIECE_EMPTY;
        }
    }
}

/**
 * パズルボード 実体生成
 * @param   p_board     パズルボード ハンドラ変数への参照
 * @retval  true        成功
 * @retval  false       失敗
 */
bool board_create(board_t **p_board)
{
    board_t *board = (board_t *)malloc(sizeof(board_t));
    if (board == NULL) return false;
    *p_board = board;
    board_piece_init(board);

    return true;
}

/**
 * パズルボード 実体削除
 * @param   p_board     パズルボード ハンドラ変数への参照
 * @retval  None
 */
void board_delete(board_t **p_board)
{
    if (*p_board == NULL) return;
    free(*p_board);
    *p_board = NULL;
}

/**
 * パズルボード ピース整列
 * @param   board       パズルボード
 * @retval  None
 */
void board_piece_alignment(board_t *board)
{
    static board_t align_pattern =
    {
        .pieces =
        {
            {PIECE_EMPTY, PIECE_WHITE, PIECE_WHITE, PIECE_WHITE, PIECE_WHITE},
            {PIECE_RED, PIECE_ORANGE, PIECE_YELLOW, PIECE_GREEN, PIECE_BLUE},
            {PIECE_RED, PIECE_ORANGE, PIECE_YELLOW, PIECE_GREEN, PIECE_BLUE},
            {PIECE_RED, PIECE_ORANGE, PIECE_YELLOW, PIECE_GREEN, PIECE_BLUE},
            {PIECE_RED, PIECE_ORANGE, PIECE_YELLOW, PIECE_GREEN, PIECE_BLUE}
        }
    };

    for (int32_t i = 0; i < BOARD_PIECES_ROW; i++)
    {
        for (int32_t j = 0; j < BOARD_PIECES_COLUMN; j++)
        {
            board->pieces[i][j] = align_pattern.pieces[i][j];
        }
    }
}

/**
 * パズルボード ピースシャッフル
 * @param   board       パズルボード
 * @retval  None
 */
void board_piece_shuffle(board_t *board)
{
    dice_t dice;
    dice_init(&dice);
    board_piece_init(board);

    for (int32_t i = 0; i < TAGET_PIECES_ROW; i++)
    {
        for (int32_t j = 0; j < TAGET_PIECES_COLUMN; j++)
        {
            board->pieces[TAGET_OFFSET_ROW + i][TAGET_OFFSET_COLUMN + j] =
                dice_roll(&dice);
        }
    }
}

/**
 * パズルボード 指定した位置のピース値を取得
 * @param   board       パズルボード
 * @param   row         位置(縦)
 * @param   column      位置(横)
 * @retval  パズルピース値
 */
piece_value_t board_get_piece(board_t *board, int32_t row, int32_t column)
{
    return board->pieces[row][column];
}

/**
 * パズルボード 比較
 * @param   b1          パズルボード 1
 * @param   b2          パズルボード 2
 * @retval  true        一致
 * @retval  false       不一致
 */
bool board_compare(board_t *b1, board_t *b2)
{
    piece_value_t v1, v2;

    for (int32_t i = 0; i < TAGET_PIECES_ROW; i++)
    {
        for (int32_t j = 0; j < TAGET_PIECES_COLUMN; j++)
        {
            v1 = b1->pieces[TAGET_OFFSET_ROW + i][TAGET_OFFSET_COLUMN + j];
            v2 = b2->pieces[TAGET_OFFSET_ROW + i][TAGET_OFFSET_COLUMN + j];
            if (v1 != v2) return false;
        }
    }

    return true;
}


/*----------------------------------------------------------------------------*/
/*                                スライド操作                                */
/*----------------------------------------------------------------------------*/

/**
 * ピース位置型
 */
typedef struct
{
    int32_t row;        ///< ピース位置(縦)
    int32_t column;     ///< ピース位置(横)
} piece_pos;

/**
 * パズルボード 空き位置探索
 * @param   board       パズルボード
 * @param   pos         ピース位置への参照
 * @retval  true        成功
 * @retval  false       失敗
 */
static bool slide_search_empty_pos(board_t *board, piece_pos *pos)
{
    for (int32_t i = 0; i < BOARD_PIECES_ROW; i++)
    {
        for (int32_t j = 0; j < BOARD_PIECES_COLUMN; j++)
        {
            if (board->pieces[i][j] == PIECE_EMPTY)
            {
                pos->row = i;
                pos->column = j;
                return true;
            }
        }
    }

    return false;
}

/**
 * パズルボード 隣接位置 取得
 * @param   ref_pos     基準となる位置
 * @param   dir         スライド方向値
 * @param   ajcnt_pos   隣接する位置
 * @retval  true        取得成功
 * @retval  false       取得失敗
 */
static bool slide_get_adjacent_pos(
    piece_pos *ref_pos, slide_dir_value_t dir, piece_pos *ajcnt_pos)
{
    piece_pos diff_pos =
    {
        .row = 0,
        .column = 0
    };

    switch (dir)
    {
        case SLIDE_DIR_UP:
            diff_pos.row = 1;
            break;

        case SLIDE_DIR_DOWN:
            diff_pos.row = -1;
            break;

        case SLIDE_DIR_LEFT:
            diff_pos.column = 1;
            break;

        case SLIDE_DIR_RIGHT:
            diff_pos.column = -1;
            break;

        default:
            return false;
    }

    ajcnt_pos->row = ref_pos->row + diff_pos.row;
    ajcnt_pos->column = ref_pos->column + diff_pos.column;

    if (ajcnt_pos->row < 0) return false;
    if (ajcnt_pos->row >= BOARD_PIECES_ROW) return false;

    if (ajcnt_pos->column < 0) return false;
    if (ajcnt_pos->column >= BOARD_PIECES_COLUMN) return false;

    return true;
}

/**
 * パズルボード 値交換
 * @param   board       パズルボード
 * @param   ref_pos     基準となる位置
 * @param   ajcnt_pos   隣接する位置
 * @retval  None
 */
static void slide_exchange_pos(
    board_t *board, piece_pos *ref_pos, piece_pos *ajcnt_pos)
{
    piece_value_t ref_val, adjacent_val;

    ref_val = board->pieces[ref_pos->row][ref_pos->column];
    adjacent_val = board->pieces[ajcnt_pos->row][ajcnt_pos->column];

    board->pieces[ref_pos->row][ref_pos->column] = adjacent_val;
    board->pieces[ajcnt_pos->row][ajcnt_pos->column] = ref_val;
}

/**
 * パズルボード ピーススライド
 * @param   board       パズルボード
 * @param   dir         スライド方向値
 * @retval  true        変更有り
 * @retval  false       変更無し
 */
bool board_slide_piece(board_t *board, slide_dir_value_t dir)
{
    piece_pos empty_pos, ajcnt_pos;

    if (slide_search_empty_pos(board, &empty_pos) == false)
    {
        return false;
    }

    if (slide_get_adjacent_pos(&empty_pos, dir, &ajcnt_pos) == false)
    {
        return false;
    }

    slide_exchange_pos(board, &empty_pos, &ajcnt_pos);
    return true;
}
