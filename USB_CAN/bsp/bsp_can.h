#include "fdcan.h"

/**
 * @brief CAN bus operation status enumeration
 * 
 * This enumeration defines the possible return statuses for CAN bus 
 * initialization, data transmission, and reception operations.
 */
typedef enum
{
    BSP_CAN_STATUS_OK,         /**< Operation completed successfully */
    BSP_CAN_STATUS_ERROR,      /**< Generic error occurred */
    BSP_CAN_STATUS_TIMEOUT,    /**< Operation timed out */
    BSP_CAN_STATUS_BUS_ERROR,  /**< CAN bus error detected (e.g., arbitration loss, stuff error) */
    BSP_CAN_STATUS_TX_FULL,    /**< Transmission buffer is full */
    BSP_CAN_STATUS_RX_EMPTY,   /**< Reception buffer is empty */
    BSP_CAN_STATUS_NOT_INIT    /**< CAN peripheral not initialized */
} bsp_can_status_t;

/**
 * @brief CAN message structure
 * 
 * This structure holds a single CAN message, including identifier, 
 * data length, and data payload. Supports both standard (11-bit) 
 * and extended (29-bit) identifiers.
 */
typedef struct
{
    uint32_t id;               /**< CAN message identifier (11-bit or 29-bit) */
    uint8_t data[2][8];        /**< Data payload (up to 64 bytes for CAN FD) */
    uint8_t len;               /**< Length of data payload (0-64 bytes) */
    uint8_t is_extended;       /**< 0 = standard ID (11-bit), 1 = extended ID (29-bit) */
    uint8_t is_fd;             /**< 0 = classic CAN, 1 = CAN FD frame */
} bsp_can_msg_t;

/**
 * @brief Initialize CAN peripheral and hardware
 * 
 * Configures the FDCAN peripheral with specified baud rate, 
 * mode (normal/loopback), and filter settings.
 * 
 * @param baud_rate Bit rate for classic CAN (e.g., 500000 for 500kbps)
 * @param fd_baud_rate Bit rate for CAN FD data phase (if used)
 * @return bsp_can_status_t Operation status (BSP_CAN_STATUS_OK on success)
 */
bsp_can_status_t bsp_can_init(uint32_t baud_rate, uint32_t fd_baud_rate);

/**
 * @brief Deinitialize CAN peripheral
 * 
 * Resets the CAN peripheral and disables associated hardware.
 * 
 * @return bsp_can_status_t Operation status (BSP_CAN_STATUS_OK on success)
 */
bsp_can_status_t bsp_can_deinit(void);

/**
 * @brief Transmit a CAN message
 * 
 * Sends a CAN message through the peripheral. Blocks until transmission 
 * completes or timeout occurs.
 * 
 * @param msg Pointer to bsp_can_msg_t structure containing message data
 * @param timeout_ms Timeout in milliseconds (0 = infinite wait)
 * @return bsp_can_status_t Operation status (BSP_CAN_STATUS_OK on success)
 */
bsp_can_status_t bsp_can_transmit(const bsp_can_msg_t *msg, uint32_t timeout_ms);

/**
 * @brief Receive a CAN message
 * 
 * Reads a received CAN message from the peripheral buffer. Blocks until a 
 * message is received or timeout occurs.
 * 
 * @param msg Pointer to bsp_can_msg_t structure to store received data
 * @param timeout_ms Timeout in milliseconds (0 = infinite wait)
 * @return bsp_can_status_t Operation status (BSP_CAN_STATUS_OK on success)
 */
bsp_can_status_t bsp_can_receive(bsp_can_msg_t *msg, uint32_t timeout_ms);

/**
 * @brief Configure CAN message filters
 * 
 * Sets up filter rules to accept/reject messages based on their identifiers.
 * Supports both standard and extended ID filtering.
 * 
 * @param filter_id Filter identifier (masked with filter_mask)
 * @param filter_mask Filter mask (0 = exact match, 1 = don't care)
 * @param is_extended 0 = filter standard IDs, 1 = filter extended IDs
 * @return bsp_can_status_t Operation status (BSP_CAN_STATUS_OK on success)
 */
bsp_can_status_t bsp_can_config_filter(uint32_t filter_id, uint32_t filter_mask, uint8_t is_extended);

/**
 * @brief Get current CAN bus error status
 * 
 * Returns detailed error information (e.g., stuff error, CRC error, arbitration loss).
 * 
 * @return uint32_t Error flags (bitmask, refer to FDCAN error register definitions)
 */
uint32_t bsp_can_get_error_status(void);
