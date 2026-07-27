// Function to generate delay in microseconds (approximate)
void delay_us(unsigned int delay)
{
    // Multiply by 12 because one loop iteration takes approximately
    // 1 microsecond (depends on processor clock speed and compiler)
    delay *= 12;

    // Empty loop used only for creating the required delay
    while(delay--);
}

// Function to generate delay in milliseconds (approximate)
void delay_ms(unsigned int delay)
{
    // Convert milliseconds to loop count
    // 1 ms = 1000 µs, so 12 × 1000 = 12000
    delay *= 12000;

    // Busy-wait loop for delay generation
    while(delay--);
}

// Function to generate delay in seconds (approximate)
void delay_s(unsigned int delay)
{
    // Convert seconds to loop count
    // 1 s = 1000 ms, so 12000 × 1000 = 12000000
    delay *= 12000000;

    // Busy-wait loop for delay generation
    while(delay--);
}
