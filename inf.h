#ifndef MCE_INF_H
#define MCE_INF_H

//======== INF Frame ======================================
#define INF_DAT_LEN                    5
#define INF_FRM_LEN                    (INF_DAT_LEN+7)

#define INF_RCV_STA                    0
#define INF_RCV_STB                    1
#define INF_RCV_LNL                    2
#define INF_RCV_LNH                    3
#define INF_RCV_CLS                    4
#define INF_RCV_COD                    5
#define INF_RCV_ARG                    6
#define INF_RCV_CBL                    10
#define INF_RCV_CBH                    11

//======== INF Code =======================================
#define SYS_INF_EBD_STP                0x00
#define SYS_INF_EBD_STA                0x01
#define SYS_INF_EBD_RST                0x02

#define SYS_INF_SYS                    0x10

#define SYS_INF_CAP                    0x20
#define SYS_INF_CAP_STA                (SYS_INF_CAP+0x01)
#define SYS_INF_CAP_STP                (SYS_INF_CAP+0x02)

#define SYS_INF_DSI                    0x30
#define SYS_INF_DSI_RST                SYS_INF_DSI
#define SYS_INF_DSI_SET                (SYS_INF_DSI+0x01)
#define SYS_INF_DSI_GET                (SYS_INF_DSI+0x02)
#define SYS_INF_DSI_INI                (SYS_INF_DSI+0x03)
#define SYS_INF_DSI_EXT                (SYS_INF_DSI+0x04)
#define SYS_INF_DSI_TST                (SYS_INF_DSI+0x05)
#define SYS_INF_DSI_USR                (SYS_INF_DSI+0x06)

#define SYS_INF_I2C                    0x40
#define SYS_INF_I2C_RST                SYS_INF_I2C
#define SYS_INF_I2C_SET                (SYS_INF_I2C+0x01)
#define SYS_INF_I2C_GET                (SYS_INF_I2C+0x02)
#define SYS_INF_I2C_INI                (SYS_INF_I2C+0x03)
#define SYS_INF_I2C_EXT                (SYS_INF_I2C+0x04)
#define SYS_INF_I2C_TST                (SYS_INF_I2C+0x05)
#define SYS_INF_I2C_USR                (SYS_INF_I2C+0x06)

#define SYS_INF_PLY                    0x50
#define SYS_INF_PLY_STA                (SYS_INF_PLY+0x01)
#define SYS_INF_PLY_PHS                (SYS_INF_PLY+0x02)
#define SYS_INF_PLY_STP                (SYS_INF_PLY+0x03)
#define SYS_INF_PLY_END                (SYS_INF_PLY+0x04)

#define SYS_INF_PNL                    0x60
#define SYS_INF_PNL_RST                (SYS_INF_PNL+0x01)
#define SYS_INF_PNL_BIST               (SYS_INF_PNL+0x07)

#define SYS_INF_QSPI                   0x70

#define SYS_INF_SPI                    0x80
#define SYS_INF_SPI_RST                SYS_INF_SPI
#define SYS_INF_SPI_SET                (SYS_INF_SPI+0x01)
#define SYS_INF_SPI_GET                (SYS_INF_SPI+0x02)
#define SYS_INF_SPI_INI                (SYS_INF_SPI+0x03)
#define SYS_INF_SPI_EXT                (SYS_INF_SPI+0x04)
#define SYS_INF_SPI_TST                (SYS_INF_SPI+0x05)
#define SYS_INF_SPI_USR                (SYS_INF_SPI+0x06)

#define SYS_INF_TST                    0x90
#define SYS_INF_TST_OPT                SYS_INF_TST
#define SYS_INF_TST_CFG                (SYS_INF_TST+0x01)
#define SYS_INF_TST_RST                (SYS_INF_TST+0x02)

#define SYS_INF_TST_STA                (SYS_INF_TST+0x03)
#define SYS_INF_TST_STP                (SYS_INF_TST+0x04)

#define SYS_INF_TST_INI_STP            (SYS_INF_TST+0x05)
#define SYS_INF_TST_PWR_STP            (SYS_INF_TST+0x06)

#define SYS_INF_TST_SHW                (SYS_INF_TST+0x07)
#define SYS_INF_TST_BST                (SYS_INF_TST+0x08)

#define SYS_INF_TST_CTL_STA            (SYS_INF_TST+0x09)
#define SYS_INF_TST_CTL_STP            (SYS_INF_TST+0x0A)

#define SYS_INF_OLED                   0xF0
#define SYS_INF_REG_SET_ERR            (SYS_INF_OLED+0x00)
#define SYS_INF_REG_SET_STP            (SYS_INF_OLED+0x01)
#define SYS_INF_ERM_SET_ERR            (SYS_INF_OLED+0x02)
#define SYS_INF_ERM_SET_STP            (SYS_INF_OLED+0x03)
#define SYS_INF_GMA_SET_ERR            (SYS_INF_OLED+0x04)
#define SYS_INF_GMA_SET_STP            (SYS_INF_OLED+0x05)
#define SYS_INF_GMA_PRG_ERR            (SYS_INF_OLED+0x06)
#define SYS_INF_GMA_PRG_STP            (SYS_INF_OLED+0x07)

#endif /* MCE_INF_H */
