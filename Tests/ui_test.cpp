#include <cstddef>

#include <gtest/gtest.h>
#include "fff.h"

#include "ui.h"
#include "window.h"

extern "C" {
DEFINE_FFF_GLOBALS;

FAKE_VALUE_FUNC(
    sb_window_t *,
    sb_window_create,
    int,
    int,
    sb_window_draw_callback,
    void *
)
FAKE_VALUE_FUNC(bool, sb_window_poll, sb_window_t *)
FAKE_VOID_FUNC(
    sb_window_set_input_callback,
    sb_window_t *,
    sb_window_input_callback,
    void *
)
FAKE_VOID_FUNC(sb_window_request_redraw, sb_window_t *)
FAKE_VOID_FUNC(sb_window_destroy, sb_window_t *)
FAKE_VOID_FUNC(sb_canvas_clear, sb_canvas_t *, sb_color_t)
}

namespace {

std::max_align_t fake_window_storage;
std::max_align_t fake_canvas_storage;

sb_window_t *fake_window()
{
    return reinterpret_cast<sb_window_t *>(&fake_window_storage);
}

sb_canvas_t *fake_canvas()
{
    return reinterpret_cast<sb_canvas_t *>(&fake_canvas_storage);
}

class UiTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        ui_destroy();
        RESET_FAKE(sb_window_create);
        RESET_FAKE(sb_window_poll);
        RESET_FAKE(sb_window_set_input_callback);
        RESET_FAKE(sb_window_request_redraw);
        RESET_FAKE(sb_window_destroy);
        RESET_FAKE(sb_canvas_clear);
        FFF_RESET_HISTORY();
    }

    void TearDown() override
    {
        ui_destroy();
    }
};

TEST_F(UiTest, CreatesWindowAndDrawsInitialState)
{
    sb_window_create_fake.return_val = fake_window();

    ASSERT_TRUE(ui_create_window());
    ASSERT_EQ(1U, sb_window_create_fake.call_count);
    EXPECT_EQ(960, sb_window_create_fake.arg0_val);
    EXPECT_EQ(960, sb_window_create_fake.arg1_val);
    EXPECT_EQ(fake_window(), sb_window_request_redraw_fake.arg0_val);

    ui_state_t *state = static_cast<ui_state_t *>(sb_window_create_fake.arg3_val);
    ASSERT_NE(nullptr, state);
    EXPECT_EQ(WIN_MAIN_MENU, state->screen);
    EXPECT_TRUE(state->redrawscreen);

    sb_window_create_fake.arg2_val(fake_canvas(), state);
    EXPECT_EQ(1U, sb_canvas_clear_fake.call_count);
    EXPECT_EQ(0, sb_canvas_clear_fake.arg1_val.red);
    EXPECT_EQ(0, sb_canvas_clear_fake.arg1_val.green);
    EXPECT_EQ(0, sb_canvas_clear_fake.arg1_val.blue);
    EXPECT_FALSE(state->redrawscreen);
}

TEST_F(UiTest, ReportsWindowCreationFailure)
{
    EXPECT_FALSE(ui_create_window());
    EXPECT_EQ(1U, sb_window_create_fake.call_count);
    EXPECT_EQ(0U, sb_window_request_redraw_fake.call_count);
}

TEST_F(UiTest, PollReturnsWindowDriverStatus)
{
    sb_window_create_fake.return_val = fake_window();
    ASSERT_TRUE(ui_create_window());

    sb_window_poll_fake.return_val = true;
    EXPECT_TRUE(ui_poll());
    EXPECT_EQ(fake_window(), sb_window_poll_fake.arg0_val);

    sb_window_poll_fake.return_val = false;
    EXPECT_FALSE(ui_poll());
}

TEST_F(UiTest, KeyboardInputChangesScreenAndRequestsRedraw)
{
    sb_window_create_fake.return_val = fake_window();
    ASSERT_TRUE(ui_create_window());

    ui_state_t *state = static_cast<ui_state_t *>(sb_window_set_input_callback_fake.arg2_val);
    ASSERT_NE(nullptr, state);
    sb_window_input_callback input_callback = sb_window_set_input_callback_fake.arg1_val;
    ASSERT_NE(nullptr, input_callback);

    sb_window_input_t input = {SB_KEY_1};
    input_callback(&input, state);
    EXPECT_EQ(WIN_POWER_SUPPLY_MENU, state->screen);
    EXPECT_TRUE(state->redrawscreen);
    EXPECT_EQ(2U, sb_window_request_redraw_fake.call_count);

    input.key = SB_KEY_ESCAPE;
    input_callback(&input, state);
    EXPECT_EQ(WIN_MAIN_MENU, state->screen);
    EXPECT_EQ(3U, sb_window_request_redraw_fake.call_count);
}

TEST_F(UiTest, DestroyReleasesWindowThroughDriver)
{
    sb_window_create_fake.return_val = fake_window();
    ASSERT_TRUE(ui_create_window());

    ui_destroy();

    ASSERT_EQ(1U, sb_window_destroy_fake.call_count);
    EXPECT_EQ(fake_window(), sb_window_destroy_fake.arg0_val);
}

}
