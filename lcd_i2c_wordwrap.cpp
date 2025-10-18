// Copyright 2025 Abhishek Mishra
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include <iostream>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <sstream>
#include <vector>

#define LCD_CHR 1
#define LCD_CMD 0

#define LINE1 0x80
#define LINE2 0xC0
#define LINE3 0x94
#define LINE4 0xD4

#define ENABLE 0b00000100
#define BACKLIGHT 0x08

int lcd_fd;
int lcd_addr = 0x27; // Change to 0x3F if needed

void lcd_byte(int bits, int mode) {
    char bits_high = mode | (bits & 0xF0) | BACKLIGHT;
    char bits_low  = mode | ((bits << 4) & 0xF0) | BACKLIGHT;
    char data[4];

    data[0] = bits_high;
    data[1] = bits_high | ENABLE;
    data[2] = bits_high & ~ENABLE;
    data[3] = bits_low;
    write(lcd_fd, data, 4);

    data[0] = bits_low | ENABLE;
    data[1] = bits_low & ~ENABLE;
    write(lcd_fd, data, 2);

    usleep(500);
}

void lcd_init() {
    lcd_byte(0x33, LCD_CMD);
    lcd_byte(0x32, LCD_CMD);
    lcd_byte(0x06, LCD_CMD);
    lcd_byte(0x0C, LCD_CMD);
    lcd_byte(0x28, LCD_CMD);
    lcd_byte(0x01, LCD_CMD);
    usleep(5000);
}

void lcd_set_line(int line) {
    lcd_byte(line, LCD_CMD);
}

void lcd_write_string(const std::string &msg) {
    for (char c : msg)
        lcd_byte(c, LCD_CHR);
}

std::vector<std::string> wrap_text(const std::string &input, int maxWidth, int maxLines) {
    std::istringstream iss(input);
    std::string word;
    std::vector<std::string> lines;
    std::string currentLine;

    while (iss >> word) {
        if (word.size() > (size_t)maxWidth)
            word = word.substr(0, maxWidth);

        if (currentLine.empty()) {
            currentLine = word;
        } else if (currentLine.size() + 1 + word.size() <= (size_t)maxWidth) {
            currentLine += " " + word;
        } else {
            lines.push_back(currentLine);
            currentLine = word;
            if ((int)lines.size() == maxLines - 1)
                break;
        }
    }
    if (!currentLine.empty() && (int)lines.size() < maxLines)
        lines.push_back(currentLine);

    for (auto &line : lines)
        line.resize(maxWidth, ' ');
    while ((int)lines.size() < maxLines)
        lines.push_back(std::string(maxWidth, ' '));

    return lines;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: sudo ./lcd \"Your long text here\"\n";
        return 1;
    }

    const char *i2c_dev = "/dev/i2c-1";
    lcd_fd = open(i2c_dev, O_RDWR);
    if (lcd_fd < 0) {
        std::cerr << "Error opening I2C device.\n";
        return 1;
    }

    if (ioctl(lcd_fd, I2C_SLAVE, lcd_addr) < 0) {
        std::cerr << "Failed to connect to LCD at address 0x"
                  << std::hex << lcd_addr << "\n";
        return 1;
    }

    lcd_init();
    std::string text = argv[1];
    auto lines = wrap_text(text, 20, 4);

    lcd_set_line(LINE1); lcd_write_string(lines[0]);
    lcd_set_line(LINE2); lcd_write_string(lines[1]);
    lcd_set_line(LINE3); lcd_write_string(lines[2]);
    lcd_set_line(LINE4); lcd_write_string(lines[3]);

    close(lcd_fd);
    return 0;
}
