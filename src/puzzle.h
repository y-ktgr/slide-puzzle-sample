/***************************************************************************//**
 * @file    puzzle.h
 * @brief   スライドパズル本体 ヘッダ.
 *//***************************************************************************/
#ifndef PUZZLE_H_INCLUDED
#define PUZZLE_H_INCLUDED
#ifdef __cplusplus
extern "C" {
#endif

#include "stdinc.h"

/// パズル型
typedef struct _puzzle_t puzzle_t;

bool puzzle_create(puzzle_t **p_puzzle, int argc, char** argv);
void puzzle_run(puzzle_t *puzzle);
void puzzle_delete(puzzle_t **p_puzzle);

#ifdef __cplusplus
}
#endif
#endif // PUZZLE_H_INCLUDED
