/***************************************************************************//**
 * @file    puzzle_ui.h
 * @brief   パズルUI ヘッダ.
 *//***************************************************************************/
#ifndef PUZZLE_UI_H_INCLUDED
#define PUZZLE_UI_H_INCLUDED
#ifdef __cplusplus
extern "C" {
#endif

#include "stdinc.h"
#include "board.h"

/// パズルUI型
typedef struct _puzzle_ui_t puzzle_ui_t;

/**
 * パズルUI シャッフルイベント 関数ポインタ型
 * @param   arg         引数
 * @retval  None
 */
typedef void (*puzzle_ui_shuffle_event_t)(void *arg);

/**
 * パズルUI スライドイベント 関数ポインタ型
 * @param   arg         引数
 * @param   dir         スライド方向値
 * @retval  None
 */
typedef void (*puzzle_ui_slide_event_t)(void *arg, slide_dir_value_t dir);

bool puzzle_ui_create(puzzle_ui_t **p_puzzle_ui, int argc, char** argv);
void puzzle_ui_config_widget(puzzle_ui_t *puzzle_ui);
void puzzle_ui_resident(puzzle_ui_t *puzzle_ui);
void puzzle_ui_delete(puzzle_ui_t **p_puzzle_ui);
void puzzle_ui_set_shuffle_event(
    puzzle_ui_t *puzzle_ui, puzzle_ui_shuffle_event_t func, void *arg);
void puzzle_ui_set_slide_event(
    puzzle_ui_t *puzzle_ui, puzzle_ui_slide_event_t func, void *arg);
void puzzle_ui_set_ref_board(puzzle_ui_t *puzzle_ui, board_t *ref_board);
void puzzle_ui_set_work_board(puzzle_ui_t *puzzle_ui, board_t *work_board);
void puzzle_ui_set_complete(puzzle_ui_t *puzzle_ui, bool value);
void puzzle_ui_redraw_request(puzzle_ui_t *puzzle_ui);

#ifdef __cplusplus
}
#endif
#endif // PUZZLE_UI_H_INCLUDED
