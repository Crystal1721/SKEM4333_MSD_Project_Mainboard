#ifndef MODULES_COMM_PROTOCOL_H_
#define MODULES_COMM_PROTOCOL_H_

#include <stdbool.h>
#include <stdint.h>

#define PROTOCOL_HEAD1        0xAA
#define PROTOCOL_HEAD2        0x55
#define PROTOCOL_MAX_PAYLOAD  32

#define PROTOCOL_TYPE_TARGET  0x01

typedef struct {
    bool    detected;
    int16_t err_x;          // pixel，Right +ve
    int16_t err_y;          // pixel，Down +ve
} target_t;

/* Raw Data */
typedef struct {
    uint8_t type;
    uint8_t len;
    uint8_t payload[PROTOCOL_MAX_PAYLOAD];
} protocol_frame_t;

/* Parse Data */
typedef struct {
    uint8_t          step;
    uint8_t          index;
    uint8_t          sum;
    protocol_frame_t frame;
} protocol_parser_t;

void protocol_parser_reset(protocol_parser_t *p);
bool protocol_parse_byte(protocol_parser_t *p, uint8_t byte, protocol_frame_t *out);
bool protocol_decode_target(const protocol_frame_t *f, target_t *out);


#endif // MODULES_COMM_PROTOCOL_H_