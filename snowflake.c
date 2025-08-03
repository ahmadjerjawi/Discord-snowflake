#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <string.h>
#include <time.h>

#define DISCORD_EPOCH_MILLISECONDS 1420070400000ULL  // discord epoch : 2015-01-01 00:00:00 UTC (google is carrying rn)

// get the timestamp in milliseconds from a discord snowflake from the id
uint64_t get_timestamp_from_snowflake(uint64_t snowflake_id) {
    uint64_t timestamp_since_discord_epoch = (snowflake_id >> 22); // first 42 bits
    return timestamp_since_discord_epoch + DISCORD_EPOCH_MILLISECONDS; //idk why but in the image i based the code on it does this
}

// convert a millisecond timestamp to a readable UTC string (idk how but there is an already code overflow page on it so we win theses this is probbably the best part of the code)
void format_utc_timestamp(uint64_t milliseconds_since_epoch, char *output_buffer, size_t buffer_size) {
    time_t seconds_part = milliseconds_since_epoch / 1000;
    int milliseconds_part = milliseconds_since_epoch % 1000;

    struct tm *utc_time = gmtime(&seconds_part);
    strftime(output_buffer, buffer_size, "%Y-%m-%d %H:%M:%S", utc_time);

    // Append milliseconds and UTC suffix (idk what is this not my comment)
    snprintf(output_buffer + strlen(output_buffer),
             buffer_size - strlen(output_buffer),
             ".%03d UTC", milliseconds_part);
}

int main() {
    uint64_t message_id_1, message_id_2;
    char message_name_1[100], message_name_2[100];

    printf("Enter label for Message 1: ");
    fgets(message_name_1, sizeof(message_name_1), stdin);
    message_name_1[strcspn(message_name_1, "\n")] = '\0';
    printf("Enter Discord Snowflake ID for %s: ", message_name_1);
    scanf("%" SCNu64, &message_id_1);
    getchar(); // Clear newline character left in buffer
    printf("Enter label for Message 2: ");
    fgets(message_name_2, sizeof(message_name_2), stdin);
    message_name_2[strcspn(message_name_2, "\n")] = '\0';
    printf("Enter Discord Snowflake ID for %s: ", message_name_2);
    scanf("%" SCNu64, &message_id_2);

    // Extract timestamps from message IDs
    uint64_t timestamp_1_ms = get_timestamp_from_snowflake(message_id_1);
    uint64_t timestamp_2_ms = get_timestamp_from_snowflake(message_id_2);

    // make timestamps to readable strings sadly without this I can't read them
    char timestamp_str_1[64], timestamp_str_2[64];
    format_utc_timestamp(timestamp_1_ms, timestamp_str_1, sizeof(timestamp_str_1));
    format_utc_timestamp(timestamp_2_ms, timestamp_str_2, sizeof(timestamp_str_2));

    // Output results
    printf("\nTimestamps:\n");
    printf("%s: %s\n", message_name_1, timestamp_str_1);
    printf("%s: %s\n", message_name_2, timestamp_str_2);

    // Compare the timestamps
    if (timestamp_1_ms < timestamp_2_ms) {
        printf("\n%s was sent earlier.\n", message_name_1);
    } else if (timestamp_2_ms < timestamp_1_ms) {
        printf("\n%s was sent earlier.\n", message_name_2);
    } else {
        printf("\nBoth messages were sent at the same time.\n");
    }

    return 0;
}

