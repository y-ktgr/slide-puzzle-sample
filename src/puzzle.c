/***************************************************************************//**
 * @file    puzzle.c
 * @brief   スライドパズル本体.
 *//***************************************************************************/
#include <stdlib.h>
#include "puzzle.h"
#include "puzzle_ui.h"
#include "board.h"
#include "piece_def.h"

/// パズル型
struct _puzzle_t
{
    board_t *ref_board;         ///< パズル見本ボード
    board_t *work_board;        ///< パズル操作ボード
    puzzle_ui_t *puzzle_ui;     ///< パズルUI
};

static void puzzle_shuffle_event(void *arg);
static void puzzle_slide_event(void *arg, slide_dir_value_t dir);

/**
 * パズル 実体生成
 * @param   p_puzzle    パズル ハンドラ変数への参照
 * @param   argc        コマンドライン引数の数
 * @param   argv        コマンドライン引数配列
 * @retval  true        成功
 * @retval  false       失敗
 */
bool puzzle_create(puzzle_t **p_puzzle, int argc, char** argv)
{
    puzzle_t *puzzle = (puzzle_t *)malloc(sizeof(puzzle_t));
    if (puzzle == NULL) return false;
    *p_puzzle = puzzle;

    if (board_create(&puzzle->ref_board) == false) return false;
    board_piece_shuffle(puzzle->ref_board);

    if (board_create(&puzzle->work_board) == false) return false;
    board_piece_alignment(puzzle->work_board);

    if (puzzle_ui_create(&puzzle->puzzle_ui, argc, argv) == false) return false;
    puzzle_ui_config_widget(puzzle->puzzle_ui);
    puzzle_ui_set_shuffle_event(
        puzzle->puzzle_ui, puzzle_shuffle_event, puzzle);
    puzzle_ui_set_slide_event(puzzle->puzzle_ui, puzzle_slide_event, puzzle);

    puzzle_ui_set_complete(puzzle->puzzle_ui, false);
    puzzle_ui_set_ref_board(puzzle->puzzle_ui, puzzle->ref_board);
    puzzle_ui_set_work_board(puzzle->puzzle_ui, puzzle->work_board);

    return true;
}

/**
 * パズル 実行
 * @param   puzzle      パズル実体への参照
 * @retval  None
 */
void puzzle_run(puzzle_t *puzzle)
{
    puzzle_ui_resident(puzzle->puzzle_ui);
}

/**
 * パズル 実体削除
 * @param   p_puzzle    パズル ハンドラ変数への参照
 * @retval  None
 */
void puzzle_delete(puzzle_t **p_puzzle)
{
    if (*p_puzzle == NULL) return;
    puzzle_t *puzzle = *p_puzzle;

    board_delete(&puzzle->ref_board);
    board_delete(&puzzle->work_board);
    puzzle_ui_delete(&puzzle->puzzle_ui);

    free(*p_puzzle);
    *p_puzzle = NULL;
}

/**
 * パズル シャッフルイベント
 * @param   arg         引数
 * @retval  None
 */
static void puzzle_shuffle_event(void *arg)
{
    puzzle_t *puzzle = arg;
    board_piece_shuffle(puzzle->ref_board);
    puzzle_ui_set_complete(puzzle->puzzle_ui, false);
    puzzle_ui_redraw_request(puzzle->puzzle_ui);
}

/**
 * パズル スライドイベント
 * @param   arg         引数
 * @param   dir         スライド方向値
 * @retval  None
 */
static void puzzle_slide_event(void *arg, slide_dir_value_t dir)
{
    puzzle_t *puzzle = arg;
    if (board_slide_piece(puzzle->work_board, dir) == false) return;

    bool value = board_compare(puzzle->ref_board, puzzle->work_board);
    puzzle_ui_set_complete(puzzle->puzzle_ui, value);
    puzzle_ui_redraw_request(puzzle->puzzle_ui);
}
