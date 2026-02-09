/***************************************************************************//**
 * @file    main.c
 * @brief   ルービックスライドパズル.
 *          これ↓の1人プレイ版.
 *          https://www.megahouse.co.jp/megatoy/products/item/4047/
 *//***************************************************************************/
#include "stdinc.h"
#include "puzzle.h"

/// 主処理
int main(int argc, char** argv)
{
    puzzle_t *puzzle;
    if (puzzle_create(&puzzle, argc, argv) == false) return -1;

    puzzle_run(puzzle);
    puzzle_delete(&puzzle);

    return 0;
}
