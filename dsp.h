#ifndef MCE_DSP_H
#define MCE_DSP_H

#define REG_ADS_ONE               1
#define REG_ADS_TWO               2

#define DSP_DEF_NLED_DLY          2                                  /* 2s */
#define DSP_DEF_NLED_OVT          5                                  /* 5s */
#define DSP_DEF_ULED_DLY          10                                 /* 10s */
#define DSP_DEF_ULED_OVT          13                                 /* 13s */

//Control Code for DSP Thread
#define DSP_CTL_REV               0
#define DSP_CTL_START             1
#define DSP_CTL_STOP              2
#define DSP_CTL_QUIT              3

//Type for DSP Channel
#define DSP_DEF_TYP_NUM           3
#define DSP_TYP_FRM               0
#define DSP_TYP_NMC               1
#define DSP_TYP_RMD               2

//========Capture ================================
#define CAP_HEX_FMT_H08           1
#define CAP_HEX_FMT_H16           2
#define CAP_HEX_FMT_H24           3
#define CAP_HEX_FMT_H32           4

//======== DSI ===================================


//======== DSI_DCS ===============================


//======== DSI_PHY ===============================
#define DSI_PHY_TYP_D             0
#define DSI_PHY_TYP_C             1

//======== DSP_Port ==============================
#define DSP_CPT_I2C               0
#define DSP_CPT_DSI               1
#define DSP_CPT_SPI               2
#define DSP_CPT_QSP               3

#define DSP_VOP_DSI               0
#define DSP_VOP_QSPI              1

//======== Gamma =================================
#define GMA_TYP_18P               0
#define GMA_TYP_25O               1
#define GMA_TYP_25N               2

#define GMA_SIZ_18P               18
#define GMA_SIZ_25O               25
#define GMA_SIZ_25N               25

//======== I2C ===================================
#define I2C_PORT_NUM              4
#define I2C_PORT_3                0                                  /* I2C3 */
#define I2C_PORT_6                1                                  /* I2C6 */
#define I2C_PORT_8                2                                  /* I2C8 */
#define I2C_PORT_9                3                                  /* I2C_GPIO */

#define I2C_PIN_SDA               0
#define I2C_PIN_SCL               1
#define I2C_PIN_NUL               255                                /* NULL */

#define I2C_PT0_SDA               48
#define I2C_PT0_SCL               49
#define I2C_PT1_SDA               23
#define I2C_PT1_SCL               24
#define I2C_PT2_SDA               115
#define I2C_PT2_SCL               114
#define I2C_PT3_SDA               I2C_PT2_SDA
#define I2C_PT3_SCL               I2C_PT2_SCL

#define I2C_FLG_ENB               0                                  /* Enabled */
#define I2C_FLG_CHG               1                                  /* Config Changed */
#define I2C_FLG_OPEN              2                                  /* Open */
#define I2C_FLG_ERR               7

//======== MIPI ==================================
#define MIPI_DSI_MODE_NUM         14

#define MIPI_DSI_MODE_VIDEO		             BIT(0)
#define MIPI_DSI_MODE_VIDEO_BURST	         BIT(1)
#define MIPI_DSI_MODE_VIDEO_SYNC_PULSE	   BIT(2)
#define MIPI_DSI_MODE_VIDEO_AUTO_VERT	     BIT(3)
#define MIPI_DSI_MODE_VIDEO_HSE		         BIT(4)
#define MIPI_DSI_MODE_VIDEO_HFP		         BIT(5)
#define MIPI_DSI_MODE_VIDEO_HBP		         BIT(6)
#define MIPI_DSI_MODE_VIDEO_HSA		         BIT(7)
#define MIPI_DSI_MODE_VSYNC_FLUSH	         BIT(8)
#define MIPI_DSI_MODE_EOT_PACKET	         BIT(9)
#define MIPI_DSI_CLOCK_NON_CONTINUOUS	     BIT(10)
#define MIPI_DSI_MODE_LPM		               BIT(11)
#define MIPI_DSI_MODE_VIDEO_BLLP	         BIT(12)
#define MIPI_DSI_MODE_VIDEO_EOF_BLLP	     BIT(13)

//======== PIO ===================================
#define PIO_LVL_LOW               0
#define PIO_LVL_HGH               1
#define PIO_LVL_NUL               255

//======== Play ==================================
#define PLY_MOD_IMG               0
#define PLY_MOD_VID               1
#define PLY_MOD_HDM               2

//======== RMD ===================================
#define RMD_DAT_LEN               16
#define RMD_FRM_LEN               (RMD_DAT_LEN+7)

#define RMD_DAT_STA               0
#define RMD_DAT_STB               1
#define RMD_DAT_LNL               2
#define RMD_DAT_LNH               3
#define RMD_DAT_CLS               4
#define RMD_DAT_DAT               5
#define RMD_DAT_SST               5
#define RMD_DAT_OUT               9
#define RMD_DAT_INP               13
#define RMD_DAT_REV               17
#define RMD_DAT_CBL               21
#define RMD_DAT_CBH               22

//======== QSPI ==================================

//======== SPI ===================================
#define SPI_PORT_NUM              3
#define SPI_PORT_1                0                                  /* SPI1 */
#define SPI_PORT_2                1                                  /* SPI_GPIO */
#define SPI_PORT_3                2                                  /* QSPI_GPIO */

#define SPI_PIN_MOSI              0
#define SPI_PIN_MISO              1
#define SPI_PIN_SCLK              2
#define SPI_PIN_CS                3
#define SPI_PIN_DIO0              4
#define SPI_PIN_DIO1              5
#define SPI_PIN_DIO2              6
#define SPI_PIN_DIO3              7
#define SPI_PIN_NUL               255                                /* NULL */

#define SPI_PT0_MOSI              57
#define SPI_PT0_MISO              56
#define SPI_PT0_SCLK              58
#define SPI_PT0_CS                59
#define SPI_PT1_MOSI              SPI_PIN_NUL
#define SPI_PT1_MISO              SPI_PIN_NUL
#define SPI_PT1_SCLK              SPI_PIN_NUL
#define SPI_PT1_CS                SPI_PIN_NUL
#define SPI_PT2_MOSI              SPI_PIN_NUL
#define SPI_PT2_MISO              SPI_PIN_NUL
#define SPI_PT2_SCLK              SPI_PIN_NUL
#define SPI_PT2_CS                SPI_PIN_NUL
#define SPI_PT3_MOSI              SPI_PIN_NUL
#define SPI_PT3_MISO              SPI_PIN_NUL
#define SPI_PT3_SCLK              SPI_PIN_NUL
#define SPI_PT3_CS                SPI_PIN_NUL
#define SPI_PT3_DIO0              32
#define SPI_PT3_DIO1              33
#define SPI_PT3_DIO2              34
#define SPI_PT3_DIO3              35

#define SPI_FMT_PTL               0
#define SPI_FMT_BIT               1
#define SPI_FMT_WOR               2
#define SPI_FMT_LEN               3

#define SPI_FLG_ENB               0                                  /* Enabled */
#define SPI_FLG_CHG               1                                  /* Config Changed */
#define SPI_FLG_OPEN              2                                  /* Open */
#define SPI_FLG_ERR               7

#define QSPI_PIO_SCLK             96
#define QSPI_PIO_CS               97
#define QSPI_PIO_DIO0             104
#define QSPI_PIO_DIO1             36
#define QSPI_PIO_DIO2             101
#define QSPI_PIO_DIO3             100

//======== NET ============================================

#endif /* MCE_DSP_H */
