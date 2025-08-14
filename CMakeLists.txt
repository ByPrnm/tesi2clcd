cmake_minimum_required(VERSION 3.13)

# 1. Impor skrip untuk menemukan Pico SDK.
#    Ini HARUS sebelum project() dan pico_sdk_init().
include(pico_sdk_import.cmake)

project(teslcdi2c C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

# 2. Inisialisasi SDK. 
#    Setelah baris ini, semua perintah 'pico_*' akan dikenali.
pico_sdk_init()

# --- Definisi Target Proyek ---

# Definisikan library custom kita
add_library(lcd_i2c_lib
    lib/lcd_i2c.c
)
# Beri tahu target lain di mana menemukan header untuk library ini
target_include_directories(lcd_i2c_lib PUBLIC ${CMAKE_CURRENT_LIST_DIR}/lib)

# Link library custom kita dengan library SDK yang dibutuhkannya
target_link_libraries(lcd_i2c_lib PUBLIC
    pico_stdlib
    hardware_i2c
)

# Definisikan executable utama
add_executable(teslcdi2c
    main.c
)

# Link executable utama dengan library custom kita
target_link_libraries(teslcdi2c
   lcd_i2c_lib
)

# --- Konfigurasi Output ---

# Aktifkan output USB dan UART untuk debugging
pico_enable_stdio_usb(teslcdi2c 1)
pico_enable_stdio_uart(teslcdi2c 0)

# Buat file .uf2 standar untuk executable utama
pico_add_extra_outputs(teslcdi2c)
