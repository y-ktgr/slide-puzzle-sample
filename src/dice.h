/***************************************************************************//**
 * @file    dice.h
 * @brief   サイコロ ヘッダ.
 *//***************************************************************************/
#ifndef DICE_H_INCLUDED
#define DICE_H_INCLUDED
#ifdef __cplusplus
extern "C" {
#endif

#include "piece_def.h"

/// サイコロ コンテキスト型
typedef struct
{
    int32_t piece_counts[PIECE_KIND_COUNT];
} dice_t;

void dice_init(dice_t *dice);
piece_value_t dice_roll(dice_t *dice);

#ifdef __cplusplus
}
#endif
#endif // DICE_H_INCLUDED
