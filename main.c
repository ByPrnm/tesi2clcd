#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "lib/lcd_i2c.h" // Sertakan library custom

// --- KONFIGURASI ---
// Ganti dengan alamat I2C yang ditemukan oleh scanner
const uint8_t LCD_ADDRESS = 0x27;

// Definisikan pin I2C yang digunakan (sesuai koneksi fisik)
const uint I2C_SDA_PIN = 4;
const uint I2C_SCL_PIN = 5;

// Gunakan periferal i2c0
i2c_inst_t *i2c_port = i2c0;

int main()
{
    // Inisialisasi standar I/O untuk printing via USB UART
    stdio_init_all();

    // 1. Inisialisasi I2C
    i2c_init(i2c_port, 100 * 1000); // 100 kHz

    // 2. Set fungsi GPIO untuk I2C
    gpio_set_function(I2C_SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL_PIN, GPIO_FUNC_I2C);

    // 3. Aktifkan pull-up internal pada pin I2C
    gpio_pull_up(I2C_SDA_PIN);
    gpio_pull_up(I2C_SCL_PIN);

    // 4. Inisialisasi LCD menggunakan library
    lcd_init(i2c_port, LCD_ADDRESS);

    // 5. Loop utama untuk menampilkan data
    int count = 0;
    char buffer[16];

    while (1)
    {
        // Hapus layar
        lcd_clear();

        // Tampilkan teks statis di baris pertama
        lcd_set_cursor(0, 0);
        lcd_string("wleeeee");

        // Tampilkan counter yang berjalan di baris kedua
        lcd_set_cursor(0, 1);
        sprintf(buffer, "Counter: %d", count);
        lcd_string(buffer);

        count++;
        sleep_ms(1000); // Tunggu 1 detik
    }

    return 0;
}