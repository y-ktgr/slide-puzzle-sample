/***************************************************************************//**
 * @file    piece_def.h
 * @brief   パズルピース定義 ヘッダ.
 *//***************************************************************************/
#ifndef PIECE_DEF_H_INCLUDED
#define PIECE_DEF_H_INCLUDED
#ifdef __cplusplus
extern "C" {
#endif

#define PIECE_KIND_COUNT        (6)     ///< ピースの種類数
#define PIECES_COUNT            (24)    ///< ピース数

/// ピースの種類毎の数
#define PIECE_COUNT_PER_KIND    (PIECES_COUNT / PIECE_KIND_COUNT)

/**
 * パズルピース値型
 */
typedef enum
{
    PIECE_EMPTY = 0,    ///< パズルピース 無し
    PIECE_WHITE,        ///< パズルピース色 白
    PIECE_RED,          ///< パズルピース色 赤
    PIECE_ORANGE,       ///< パズルピース色 橙
    PIECE_YELLOW,       ///< パズルピース色 黄
    PIECE_GREEN,        ///< パズルピース色 緑
    PIECE_BLUE          ///< パズルピース色 青
} piece_value_t;

#ifdef __cplusplus
}
#endif
#endif // PIECE_DEF_H_INCLUDED
