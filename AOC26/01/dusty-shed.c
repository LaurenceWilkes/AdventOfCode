#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>

int main() {
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) return 1;


    // The numbers are three digits long
    char line[8];
    int counts[1000] = {0};

    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\r\n")] = '\0';

	int val = atoi(line);
	counts[val] += 1;
    }

    fclose(file);

    int first = 0, firstCount = 0;
    int second = 0, secondCount = 0;
    int third = 0, thirdCount = 0;

    for (int i = 0; i < 1000; ++i) {
	if (counts[i] == 0) continue;
	if (counts[i] > firstCount) {
	    thirdCount = secondCount; third = second;
	    secondCount = firstCount; second = first;
	    firstCount = counts[i]; first = i;
	} else if (counts[i] > secondCount) {
	    thirdCount = secondCount; third = second;
	    secondCount = counts[i]; second = i;
	} else if (counts[i] > thirdCount) {
	    thirdCount = counts[i]; third = i;
	} 
    }

    printf("Most common \n");
    printf("first value: %d\n", first);
    printf("second value: %d\n", second);
    printf("third value: %d\n", third);
    printf("\n");
    printf("Part one: %d\n\n", first * second * third);

    // Remove rare exceptions
    first = second = third = 0;
    firstCount = secondCount = thirdCount = INT_MAX;

    for (int i = 0; i < 1000; ++i) {
	if (counts[i] == 0) continue;
	if (counts[i] < firstCount) {
	    thirdCount = secondCount; third = second;
	    secondCount = firstCount; second = first;
	    firstCount = counts[i]; first = i;
	} else if (counts[i] < secondCount) {
	    thirdCount = secondCount; third = second;
	    secondCount = counts[i]; second = i;
	} else if (counts[i] < thirdCount) {
	    thirdCount = counts[i]; third = i;
	} 
    }

    printf("Least common \n");
    printf("first value: %d\n", first);
    printf("second value: %d\n", second);
    printf("third value: %d\n", third);
    printf("\n");
    printf("Part two: %d\n", first * second * third);

    return 0;
} // main
