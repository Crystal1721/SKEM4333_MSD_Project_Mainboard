#include "protocol.h"

enum {
    STEP_HEAD1 = 0,
    STEP_HEAD2,
    STEP_TYPE,
    STEP_LEN,
    STEP_PAYLOAD,
    STEP_CHECKSUM,
};

void protocol_parser_reset(protocol_parser_t *p)
{
    p->step  = STEP_HEAD1;
    p->index = 0;
    p->sum   = 0;
}

bool protocol_parse_byte(protocol_parser_t *p, uint8_t byte, protocol_frame_t *out)
{
    switch (p->step) {
    case STEP_HEAD1:
        if (byte == PROTOCOL_HEAD1)
            p->step = STEP_HEAD2;
        break;

    case STEP_HEAD2:
        if (byte == PROTOCOL_HEAD2)
            p->step = STEP_TYPE;
        else if (byte != PROTOCOL_HEAD1)        
            p->step = STEP_HEAD1;
        break;

    case STEP_TYPE:
        p->frame.type = byte;
        p->sum        = byte;
        p->step       = STEP_LEN;
        break;

    case STEP_LEN:
        if (byte > PROTOCOL_MAX_PAYLOAD) {      
            protocol_parser_reset(p);
            break;
        }
        p->frame.len = byte;
        p->sum      += byte;
        p->index     = 0;
        p->step      = (byte == 0) ? STEP_CHECKSUM : STEP_PAYLOAD;
        break;

    case STEP_PAYLOAD:
        p->frame.payload[p->index++] = byte;
        p->sum += byte;
        if (p->index >= p->frame.len)
            p->step = STEP_CHECKSUM;
        break;

    case STEP_CHECKSUM: {
        bool ok = (byte == p->sum);
        if (ok)
            *out = p->frame;
        protocol_parser_reset(p);
        return ok;
    }
    }
    return false;
}

static int16_t read_i16_le(const uint8_t *b)
{
    return (int16_t)((uint16_t)b[0] | ((uint16_t)b[1] << 8));
}

bool protocol_decode_target(const protocol_frame_t *f, target_t *out)
{
    if (f->type != PROTOCOL_TYPE_TARGET || f->len != 5)
        return false;

    out->detected = (f->payload[0] != 0);
    out->err_x    = read_i16_le(&f->payload[1]);
    out->err_y    = read_i16_le(&f->payload[3]);
    return true;
}