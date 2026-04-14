#include <stdio.h>
#include <string.h>
#include "sdkconfig.h"
#include "stdint.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "esp_log.h"
#include "driver/uart.h"
#include "string.h"
#include "driver/gpio.h"

#include <sys/unistd.h>
#include <sys/stat.h>
#include "esp_err.h"
#include "esp_spiffs.h"

#define USB_MODE_HOST       0x06
#define USB_MODE_HOST_RESET 0x07
#define CMD_CHECK_EXIST     0x06      /* Chip check */
#define CMD_CHECK_DATA      0xCC      /* DATA for check*/
#define CMD_CHECK_DATA_NOT  0x33      /* DATA for check logic not */
#define CMD_SET_USB_MODE    0x15      /* Setup the module work mode, with enable or disable state */
#define CMD_SET_ENDP6       0x1C      /* Device Mode: setup endpoint 2 receiver */
#define CMD_GET_STATUS      0x22      /* Get interrupt state */
#define CMD_RD_USB_DATA     0x28      /* block read from usb device, and release buffer */
#define CMD_WR_USB_DATA7    0x2B      /* write to usb endpoint 2 */
#define CMD_SET_RETRY       0x0B      /* Host Mode: setup usb token retry times */
#define CMD_ISSUE_TOKEN     0x4F      /* Host Mode: issue the token */
#define CMD_SET_ADDRESS     0x45      /* Host Mode: Control-setup usb address */
#define CMD_SET_USB_ADDRESS 0x13      /* Host Mode: Control-setup usb address */
#define CMD_GET_DESCR       0x46      /* Host Mode: Control-get descriptor */
#define CMD_SET_CONFIG      0x49      /* Host Mode: Control-config and enable the device */
/* ********************************************************************************************************************* */
/* Return Values */
#define CMD_RET_SUCCESS     0x51      /* success */
#define CMD_RET_ABORT       0x5F      /* fail */

#define USB_INT_SUCCESS     0x14      /* token successful sent */
#define USB_INT_CONNECT     0x15      /* detect usb device plug in */
#define USB_INT_DISCONNECT  0x16      /* detect usb device plug out */
#define USB_INT_BUF_OVER    0x17      /* USB control buffer overflow */
#define USB_INT_DISK_READ   0x1D      /* USB storage, read request */
#define USB_INT_DISK_WRITE  0x1E      /* USB storage, write request */
#define USB_INT_DISK_ERR    0x1F      /* USB storage, fail */

/* ********************************************************************************************************************* */
/* USB package identifer PID, for host mode */
#define DEF_USB_PID_IN      0x09


#define DESC_TYPE_DEVICE    0x01
#define DESC_TYPE_CONFIG    0x02
#define DEVICE_ADDRESS      0x02
#define DEVICE_CFG          0x01

#define ENDP_SIX_MODE_x80          0x80
#define ENDP_SIX_MODE_xC0          0xC0
#define CMD_CLR_STALL		       0x41
#define ENDP_IN_AND_PID            0x19

#define SYNC1               0x57
#define SYNC2               0xAB



#define CHECK_DISK_CONNECTION   0x30
#define CHECK_DISK_MOUNT        0x31
#define CMD_FILE_OPEN           0x32
#define CMD_SET_FILE_NAME       0x2F
#define CMD_BYTE_READ           0x3A
#define CMD_BYTE_RD_GO          0x3B
#define CMD_RD_USB_DATA0        0x27
#define CMD_FILE_CLOSE          0x36
#define RET_SUCCESS             0x14    
#define READY_TO_READ           0x1D  
#define CMD_GET_FILE_SIZE       0x0C  
#define FILE_SIZE_CONST         0x68 

#define TXD_PIN (GPIO_NUM_13)
#define RXD_PIN (GPIO_NUM_14)


extern int my_global_int;






// Use settings defined above to initialize and mount SPIFFS filesystem.
// Note: esp_vfs_spiffs_register is an all-in-one convenience function.
bool SPIFFS_init();
bool SPIFFS_writex(char *file_name, char *mesaj);
//char *SPIFFS_readx(char *file_name);

void ch376_write_multi(int len);
char ch376_read();
bool ch376_check();
bool usb_bellek_rutin();
uint8_t usb_bellek_check();
bool open_file();
bool disk_con();
bool disk_mount();
void set_file_name_vakit();
void set_file_name_mesaj();
bool ch376_host_init();
bool ch376_setup();
void close_file();
bool check_disk();
void get_file_size();
char ready_go();
bool check_ready_to_read_multi_bytes(char size_low, char size_high);
char *get_mesaj();
char *get_vakit();
void uart_init(void);
void SPIFFS_deinit();

