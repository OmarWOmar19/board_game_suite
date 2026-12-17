cmake_minimum_required(VERSION 3.16)
project(board_game_suite LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(board_game_suite
    main.cpp

    application/game_application.cpp
    application/game_factory.cpp

    games/xo/xo_board.cpp
    games/xo/xo_console_ui.cpp
    games/xo/xo_session.cpp

    games/numerical_tic_tac_toe/numerical_board.cpp
    games/numerical_tic_tac_toe/numerical_session.cpp
    games/numerical_tic_tac_toe/numerical_console_ui.cpp
    games/numerical_tic_tac_toe/numerical_minimax_player.cpp

    games/infinity_tic_tac_toe/infinity_board.cpp
    games/infinity_tic_tac_toe/infinity_session.cpp
    games/infinity_tic_tac_toe/infinity_console_ui.cpp
    games/infinity_tic_tac_toe/infinity_minimax_player.cpp

    games/xo4_tic_tac_toe/xo4_board.cpp
    games/xo4_tic_tac_toe/xo4_session.cpp
    games/xo4_tic_tac_toe/xo4_console_ui.cpp
    games/xo4_tic_tac_toe/xo4_minimax_player.cpp

    games/xo5_tic_tac_toe/xo5_board.cpp
    games/xo5_tic_tac_toe/xo5_session.cpp
    games/xo5_tic_tac_toe/xo5_console_ui.cpp
    games/xo5_tic_tac_toe/xo5_minimax_player.cpp

    games/word_tic_tac_toe/word_board.cpp
    games/word_tic_tac_toe/word_session.cpp
    games/word_tic_tac_toe/word_console_ui.cpp
    games/word_tic_tac_toe/word_minimax_player.cpp

    games/misere_tic_tac_toe/misere_board.cpp
    games/misere_tic_tac_toe/misere_session.cpp
    games/misere_tic_tac_toe/misere_console_ui.cpp
    games/misere_tic_tac_toe/misere_minimax_player.cpp

    games/diamond_tic_tac_toe/diamond_board.cpp
    games/diamond_tic_tac_toe/diamond_session.cpp
    games/diamond_tic_tac_toe/diamond_console_ui.cpp
    games/diamond_tic_tac_toe/diamond_minimax_player.cpp

    games/memory_tic_tac_toe/memory_board.cpp
    games/memory_tic_tac_toe/memory_session.cpp
    games/memory_tic_tac_toe/memory_console_ui.cpp
    
    games/pyramid_tic_tac_toe/pyramid_board.cpp
    games/pyramid_tic_tac_toe/pyramid_session.cpp
    games/pyramid_tic_tac_toe/pyramid_console_ui.cpp
    games/pyramid_tic_tac_toe/pyramid_minimax_player.cpp

    games/sus_tic_tac_toe/sus_board.cpp
    games/sus_tic_tac_toe/sus_session.cpp
    games/sus_tic_tac_toe/sus_console_ui.cpp
    games/sus_tic_tac_toe/sus_minimax_player.cpp

    games/four_in_a_row/four_board.cpp
    games/four_in_a_row/four_session.cpp
    games/four_in_a_row/four_console_ui.cpp
    games/four_in_a_row/four_minimax_player.cpp

    utility/int_handling.cpp
    utility/io_handling.cpp
)

target_include_directories(board_game_suite PRIVATE
    ${CMAKE_SOURCE_DIR}/games/
    ${CMAKE_SOURCE_DIR}/application/
    ${CMAKE_SOURCE_DIR}/framework/
    ${CMAKE_SOURCE_DIR}/utility/
)