#include "functions.h"
// Function to extract bits between the indices `start` and `end` (inclusive)
unsigned short extract_bits(unsigned int value, int start, int end) {
    // Ensure the `start` index is greater than or equal to `end`, 
    // and both are within valid bounds (0 to 31)
    if (start < end || start >= 32 || end < 0) {
        return 0; // Return 0 for invalid input
    }

    // Calculate the number of bits to extract
    int num_bits = start - end + 1;

    // Create a mask to isolate the desired bits
    unsigned int mask = ((1U << num_bits) - 1) << end;

    // Isolate the bits using the mask and shift them to the rightmost position
    unsigned short result = (value & mask) >> end;

    return result; // Return the extracted bits as an unsigned short
}

/* 
 * Function to represent a 32-bit value `res` on the LEDs, 8 bits at a time.
 * The `position` parameter determines which 8 bits to display:
 *   - Position 0: Display the least significant byte (LSB)
 *   - Position 1: Display the next 8 bits, and so on.
 */
void represent_on_leds(unsigned int res, int position) {
    // Validate the position (must be between 0 and 3)
    if (position < 0 || position > 3) {
        // Invalid position; do nothing
        return;
    }

    // Extract 8 bits (1 byte) corresponding to the given position
    unsigned char aus = (res >> (8 * position)) & 0xFF;

    // Output the extracted byte to the LEDs
    LED_Out(aus);
}

/* Converts an integer (e.g. 10) into a null-terminated string ("10") */
void int_to_str(int num, char *out)
{
    char temp[12];  /* Enough for a 32-bit int plus sign */
    int i = 0;
    int j = 0;
    unsigned int val;

    if (num == 0) {
        out[0] = '0';
        out[1] = '\0';
        return;
    }

    if (num < 0) {
        out[j++] = '-';
        val = (unsigned int)(-num);
    } else {
        val = (unsigned int)num;
    }

    /* Extract digits in reverse order */
    while (val > 0U) {
        temp[i++] = (char)('0' + (val % 10U));
        val /= 10U;
    }

    /* Reverse them into the output buffer */
    while (i > 0) {
        out[j++] = temp[--i];
    }
    out[j] = '\0';
}

/* Joins str1 + str2 into dest (make sure dest is big enough for both + '\0') */
void concat_strings(char *dest, const char *str1, const char *str2)
{
    int i = 0;
    int j = 0;

    while (str1[j] != '\0') {
        dest[i++] = str1[j++];
    }

    j = 0;
    while (str2[j] != '\0') {
        dest[i++] = str2[j++];
    }

    dest[i] = '\0';
}
