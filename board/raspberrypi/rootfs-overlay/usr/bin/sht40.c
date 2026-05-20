#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <linux/i2c-dev.h>
#include <sys/ioctl.h>

#define SHT40_ADDR      0x44
#define SHT40_CMD_HIGH  0xFD
#define I2C_BUS         "/dev/i2c-1"

/* CRC-8 checksum verification */
uint8_t crc8(uint8_t *data, int len) {
    uint8_t crc = 0xFF;
    for (int i = 0; i < len; i++) {
        crc ^= data[i];
        for (int b = 0; b < 8; b++) {
            if (crc & 0x80)
                crc = (crc << 1) ^ 0x31;
            else
                crc <<= 1;
        }
    }
    return crc;
}

int main() {
    int fd;
    uint8_t cmd = SHT40_CMD_HIGH;
    uint8_t buf[6];

    /* Open I2C bus */
    fd = open(I2C_BUS, O_RDWR);
    if (fd < 0) {
        perror("Failed to open I2C bus");
        return 1;
    }

    /* Set I2C slave address */
    if (ioctl(fd, I2C_SLAVE, SHT40_ADDR) < 0) {
        perror("Failed to set I2C address");
        close(fd);
        return 1;
    }

    /* Send measurement command */
    if (write(fd, &cmd, 1) != 1) {
        perror("Failed to send command");
        close(fd);
        return 1;
    }

    /* Wait for measurement */
    usleep(10000);

    /* Read 6 bytes */
    if (read(fd, buf, 6) != 6) {
        perror("Failed to read data");
        close(fd);
        return 1;
    }

    /* Verify CRC */
    if (crc8(buf, 2) != buf[2]) {
        fprintf(stderr, "Temperature CRC error!\n");
        close(fd);
        return 1;
    }
    if (crc8(buf + 3, 2) != buf[5]) {
        fprintf(stderr, "Humidity CRC error!\n");
        close(fd);
        return 1;
    }

    /* Convert raw values */
    uint16_t t_raw = (buf[0] << 8) | buf[1];
    uint16_t h_raw = (buf[3] << 8) | buf[4];

    float temp = -45.0 + 175.0 * ((float)t_raw / 65535.0);
    float humi = -6.0 + 125.0 * ((float)h_raw / 65535.0);

    /* Clamp humidity */
    if (humi > 100.0) humi = 100.0;
    if (humi < 0.0)   humi = 0.0;

    printf("Temperature: %.2f C\n", temp);
    printf("Humidity:    %.2f %%\n", humi);

    close(fd);
    return 0;
}
