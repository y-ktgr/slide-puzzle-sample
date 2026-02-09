/***************************************************************************//**
 * @file    dice.c
 * @brief   サイコロ.
 *          ピースの種類ごとの数も管理する.
 *//***************************************************************************/
#include <stdlib.h>
#include <time.h>
#include "stdinc.h"
#include "dice.h"

static int32_t get_piece_remaind_count(dice_t *dice);
static int32_t get_random_value(void);

/**
 * サイコロ 初期化
 * @param   dice        サイコロ実体への参照
 * @retval  None
 */
void dice_init(dice_t *dice)
{
    srand((unsigned int)time(NULL));

    for (int32_t i = 0; i < PIECE_KIND_COUNT; i++)
    {
        dice->piece_counts[i] = PIECE_COUNT_PER_KIND;
    }
}

/**
 * サイコロ 振る
 * @param   dice        サイコロ実体への参照
 * @retval  パズルピース値
 */
piece_value_t dice_roll(dice_t *dice)
{
    int32_t value;
    if (get_piece_remaind_count(dice) <= 0) return PIECE_EMPTY;

    while (true)
    {
        value = get_random_value();
        if (dice->piece_counts[value] <= 0) continue;
        dice->piece_counts[value]--;
        break;
    }

    return (piece_value_t)(PIECE_WHITE + value);
}

/**
 * サイコロ ピース残数 取得
 * @param   dice        サイコロ実体への参照
 * @retval  ピース残数値
 */
static int32_t get_piece_remaind_count(dice_t *dice)
{
    int32_t sum = 0;

    for (int32_t i = 0; i < PIECE_KIND_COUNT; i++)
    {
        sum += dice->piece_counts[i];
    }

    return sum;
}

/**
 * 乱数値 取得
 * @param   None
 * @retval  0 ～ 5
 */
static int32_t get_random_value(void)
{
    double retio = (double)rand() / (double)((int64_t)RAND_MAX + 1);
    return (int32_t)((double)PIECE_KIND_COUNT * retio);
}
