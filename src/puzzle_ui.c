/***************************************************************************//**
 * @file    puzzle_ui.c
 * @brief   パズルUI.
 *//***************************************************************************/
#include <stdlib.h>
#include "puzzle_ui.h"
#include "draw.h"

#include <gtk/gtk.h>    // Need "libgtk-3-dev" package.
// Gtk/Box              https://docs.gtk.org/gtk3/class.Box.html
// Gtk/Button           https://docs.gtk.org/gtk3/class.Button.html
// Gtk/DrawingArea      https://docs.gtk.org/gtk3/class.DrawingArea.html
// Gtk/Label            https://docs.gtk.org/gtk3/class.Label.html
// Gtk/Separator        https://docs.gtk.org/gtk3/class.Separator.html
// Gtk/Window           https://docs.gtk.org/gtk3/class.Window.html
// Gtk/Text Attributes and Markup
//                      https://docs.gtk.org/Pango/pango_markup.html

/// ウィンドウ タイトル
#define PUZZLE_UI_TITLE     "Rubik Slide Puzzle"

/// 説明テキスト
#define DESCRIPTION         "カーソルキーでスライドし、見本に合わせよう。"

/// 完了テキスト
#define COMPLETED_TEXT \
"<span foreground=\"green\" size=\"xx-large\"><b>Completed !!!</b></span>"

#define WIDGET_MARGIN       (10)    ///< ウィジェット間の隙間

/// パズルUI型
struct _puzzle_ui_t
{
    GtkWidget *window;          ///< GTK ウィンドウ ウィジェット
    GtkWidget *lbl_result;      ///< GTK ラベル ウィジェット - 結果表示用
    GtkWidget *da_ref;          ///< GTK 描画エリア ウィジェット - 見本用
    GtkWidget *da_work;         ///< GTK 描画エリア ウィジェット - 操作用

    bool completed;             ///< 完了フラグ
    board_t *ref_board;         ///< パズル見本ボード
    board_t *work_board;        ///< パズル操作ボード

    puzzle_ui_shuffle_event_t shuffle_func;     ///< シャッフルイベント関数
    void *shuffle_arg;                          ///< シャッフルイベント引数

    puzzle_ui_slide_event_t slide_func;         ///< スライドイベント関数
    void *slide_arg;                            ///< スライドイベント引数
};

static void btn_shuffle_clicked_event(GtkButton *btn, gpointer data);
static gboolean window_key_press_event(
    GtkWidget* window, GdkEventKey *event, gpointer data);
static gboolean da_ref_draw_event(GtkWidget *da, cairo_t *cr, gpointer data);
static gboolean da_work_draw_event(GtkWidget *da, cairo_t *cr, gpointer data);

/**
 * パズルUI 初期化
 * @param   p_puzzle_ui パズルUI ハンドラ変数への参照
 * @param   argc        コマンドライン引数の数
 * @param   argv        コマンドライン引数配列
 * @retval  true        成功
 * @retval  false       失敗
 */
bool puzzle_ui_create(puzzle_ui_t **p_puzzle_ui, int argc, char** argv)
{
    puzzle_ui_t *puzzle_ui = (puzzle_ui_t *)malloc(sizeof(puzzle_ui_t));
    if (puzzle_ui == NULL) return false;
    *p_puzzle_ui = puzzle_ui;

    gtk_init(&argc, &argv);
    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);

    puzzle_ui->window = window;
    puzzle_ui->lbl_result = NULL;
    puzzle_ui->da_ref = NULL;
    puzzle_ui->da_work = NULL;
    puzzle_ui->completed = false;
    puzzle_ui->ref_board = NULL;
    puzzle_ui->work_board = NULL;
    puzzle_ui->shuffle_func = NULL;
    puzzle_ui->shuffle_arg = NULL;
    puzzle_ui->slide_func = NULL;
    puzzle_ui->slide_arg = NULL;
    draw_init();

    return true;
}

/**
 * パズルUI ウィジェット構築(左側)
 * @param   puzzle_ui   パズルUI実体への参照
 * @retval  Boxウィジェット
 */
static GtkWidget *puzzle_ui_config_widget_left(puzzle_ui_t *puzzle_ui)
{
    // 縦方向 Box
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, WIDGET_MARGIN);

    // タイトル Label
    GtkWidget *lbl = gtk_label_new("見本");

    // パズル見本ボード用 DrawingArea
    GtkWidget *da = gtk_drawing_area_new();
    puzzle_ui->da_ref = da;
    gtk_widget_set_halign(da, GTK_ALIGN_CENTER);
    gtk_widget_set_size_request(da, DA_WIDTH, DA_HEIGHT);
    g_signal_connect(da, "draw", G_CALLBACK(da_ref_draw_event), puzzle_ui);

    // シャッフル Button
    GtkWidget *btn = gtk_button_new_with_label("シャッフル");
    gtk_widget_set_halign(btn, GTK_ALIGN_CENTER);
    g_signal_connect(
        btn, "clicked", G_CALLBACK(btn_shuffle_clicked_event), puzzle_ui);

    // 構成
    gtk_container_add(GTK_CONTAINER(box), lbl);
    gtk_container_add(GTK_CONTAINER(box), da);
    gtk_container_add(GTK_CONTAINER(box), btn);

    return box;
}

/**
 * パズルUI ウィジェット構築(右側)
 * @param   puzzle_ui   パズルUI実体への参照
 * @retval  Boxウィジェット
 */
static GtkWidget *puzzle_ui_config_widget_right(puzzle_ui_t *puzzle_ui)
{
    // 縦方向 Box
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, WIDGET_MARGIN);

    // 説明 Label
    GtkWidget *lbl_note = gtk_label_new(DESCRIPTION);

    // パズル操作ボード用 DrawingArea
    GtkWidget *da = gtk_drawing_area_new();
    puzzle_ui->da_work = da;
    gtk_widget_set_halign(da, GTK_ALIGN_CENTER);
    gtk_widget_set_size_request(da, DA_WIDTH, DA_HEIGHT);
    g_signal_connect(da, "draw", G_CALLBACK(da_work_draw_event), puzzle_ui);

    // 状態表示 Label
    GtkWidget *lbl_result = gtk_label_new("");
    puzzle_ui->lbl_result = lbl_result;
    gtk_widget_set_halign(lbl_result, GTK_ALIGN_CENTER);
    gtk_label_set_use_markup(GTK_LABEL(lbl_result), TRUE);

    // 構成
    gtk_container_add(GTK_CONTAINER(box), lbl_note);
    gtk_container_add(GTK_CONTAINER(box), da);
    gtk_container_add(GTK_CONTAINER(box), lbl_result);

    return box;
}

/**
 * パズルUI ウィジェット構築
 * @param   puzzle_ui   パズルUI実体への参照
 * @retval  None
 */
void puzzle_ui_config_widget(puzzle_ui_t *puzzle_ui)
{
    // Window
    GtkWidget *window = puzzle_ui->window;
    gtk_window_set_title(GTK_WINDOW(window), PUZZLE_UI_TITLE);
    //gtk_widget_set_size_request(window, 600, 480);
    gtk_window_set_resizable(GTK_WINDOW(window), false);
    gtk_container_set_border_width(GTK_CONTAINER(window), WIDGET_MARGIN);
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    g_signal_connect(window,
        "key-press-event", G_CALLBACK(window_key_press_event), puzzle_ui);

    // 横方向 Box
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, WIDGET_MARGIN);

    // 左側のウィジェット
    GtkWidget *wgt_l = puzzle_ui_config_widget_left(puzzle_ui);

    // 縦セパレータ
    GtkWidget *sep = gtk_separator_new (GTK_ORIENTATION_VERTICAL);

    // 右側のウィジェット
    GtkWidget *wgt_r = puzzle_ui_config_widget_right(puzzle_ui);

    // 構成
    gtk_container_add(GTK_CONTAINER(window), box);
    gtk_container_add(GTK_CONTAINER(box), wgt_l);
    gtk_container_add(GTK_CONTAINER(box), sep);
    gtk_container_add(GTK_CONTAINER(box), wgt_r);
}

/**
 * パズルUI 常駐処理
 * @param   puzzle_ui   パズルUI実体への参照
 * @retval  None
 */
void puzzle_ui_resident(puzzle_ui_t *puzzle_ui)
{
    gtk_widget_show_all(puzzle_ui->window);
    gtk_main();     // main loop
}

/**
 * パズルUI 実体削除
 * @param   p_puzzle_ui パズルUI ハンドラ変数への参照
 * @retval  None
 */
void puzzle_ui_delete(puzzle_ui_t **p_puzzle_ui)
{
    if (*p_puzzle_ui == NULL) return;
    draw_finit();
    free(*p_puzzle_ui);
    *p_puzzle_ui = NULL;
}

/**
 * パズルUI シャッフルイベント関数 登録
 * @param   puzzle_ui   パズルUI実体への参照
 * @param   func        シャッフルイベント コールバック関数
 * @param   arg         引数
 * @retval  None
 */
void puzzle_ui_set_shuffle_event(
    puzzle_ui_t *puzzle_ui, puzzle_ui_shuffle_event_t func, void *arg)
{
    puzzle_ui->shuffle_func = func;
    puzzle_ui->shuffle_arg = arg;
}

/**
 * パズルUI スライドイベント関数 登録
 * @param   puzzle_ui   パズルUI実体への参照
 * @param   func        スライドイベント コールバック関数
 * @param   arg         引数
 * @retval  None
 */
void puzzle_ui_set_slide_event(
    puzzle_ui_t *puzzle_ui, puzzle_ui_slide_event_t func, void *arg)
{
    puzzle_ui->slide_func = func;
    puzzle_ui->slide_arg = arg;
}

/**
 * パズルUI 見本ボード 設定
 * @param   puzzle_ui   パズルUI実体への参照
 * @param   ref_board   パズル見本ボードへの参照
 * @retval  None
 */
void puzzle_ui_set_ref_board(puzzle_ui_t *puzzle_ui, board_t *ref_board)
{
    puzzle_ui->ref_board = ref_board;
}

/**
 * パズルUI 操作ボード 設定
 * @param   puzzle_ui   パズルUI実体への参照
 * @param   work_board  パズル操作ボードへの参照
 * @retval  None
 */
void puzzle_ui_set_work_board(puzzle_ui_t *puzzle_ui, board_t *work_board)
{
    puzzle_ui->work_board = work_board;
}

/**
 * パズルUI 完了表示設定
 * @param   puzzle_ui   パズルUI実体への参照
 * @param   value       完了(true) / 未完了(false)
 * @retval  None
 */
void puzzle_ui_set_complete(puzzle_ui_t *puzzle_ui, bool value)
{
    puzzle_ui->completed = value;
    if (value)
    {
        gtk_label_set_label(GTK_LABEL(puzzle_ui->lbl_result), COMPLETED_TEXT);
    }
    else
    {
        gtk_label_set_label(GTK_LABEL(puzzle_ui->lbl_result), "");
    }
}

/**
 * パズルUI 再描画要求
 * @param   puzzle_ui   パズルUI実体への参照
 * @retval  None
 */
void puzzle_ui_redraw_request(puzzle_ui_t *puzzle_ui)
{
    gtk_widget_queue_draw(puzzle_ui->da_ref);
    gtk_widget_queue_draw(puzzle_ui->da_work);
}


/// シャッフルボタン クリックイベント
static void btn_shuffle_clicked_event(GtkButton *btn, gpointer data)
{
    puzzle_ui_t *puzzle_ui = data;
    if (puzzle_ui->shuffle_func == NULL) return;
    puzzle_ui->shuffle_func(puzzle_ui->shuffle_arg);
}

/// ウィンドウ キープレスイベント
static gboolean window_key_press_event(
    GtkWidget* window, GdkEventKey *event, gpointer data)
{
    puzzle_ui_t *puzzle_ui = data;
    if (puzzle_ui->completed) return FALSE;
    if (puzzle_ui->slide_func == NULL) return FALSE;

    slide_dir_value_t dir;
    switch (event->keyval)
    {
        case GDK_KEY_Left:
            dir = SLIDE_DIR_LEFT;
            break;

        case GDK_KEY_Up:
            dir = SLIDE_DIR_UP;
            break;

        case GDK_KEY_Right:
            dir = SLIDE_DIR_RIGHT;
            break;

        case GDK_KEY_Down:
            dir = SLIDE_DIR_DOWN;
            break;

        default:
            return FALSE;
    }

    puzzle_ui->slide_func(puzzle_ui->slide_arg, dir);

    //g_print("keyval=%d static=%d string=%s\n",
    //    event->keyval, event->state, event->string);
    return FALSE;
}

/// 見本ボード 描画エリア 描画イベント
static gboolean da_ref_draw_event(GtkWidget *da, cairo_t *cr, gpointer data)
{
    puzzle_ui_t *puzzle_ui = data;
    draw(cr, puzzle_ui->ref_board);
    return FALSE;
}

/// 作業ボード 描画エリア 描画イベント
static gboolean da_work_draw_event(GtkWidget *da, cairo_t *cr, gpointer data)
{
    puzzle_ui_t *puzzle_ui = data;
    draw(cr, puzzle_ui->work_board);
    return FALSE;
}
