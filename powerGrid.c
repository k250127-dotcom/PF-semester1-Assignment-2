#include<stdio.h>

#define COL 3
#define ROW 3
#define POWER_BIT 0
#define OVERLOAD_BIT 1  
#define MAINTENANCE_BIT 2

void UpdateStatus(int grid[ROW][COL]){
    int col,row,action,flag;

    printf("Enter Coordinates");
    printf("Enter Row: ");
    scanf("%d", &row);
    printf("Enter Column: ");
    scanf("%d", &col);

    if (row < 0 || row >= ROW || col < 0 || col >= COL) {
        printf("Invalid coordinates! Please use values between 0 and %d.\n", ROW-1);
        return;
    }

    printf("Which flag to update?\n");
    printf("1. Power Status (Bit %d)\n", POWER_BIT);
    printf("2. Overload Warning (Bit %d)\n", OVERLOAD_BIT);
    printf("3. Maintenance Required (Bit %d)\n", MAINTENANCE_BIT);
    printf("Enter your choice (1-3): ");
    scanf("%d", &flag);

    int bit_position;
    switch(flag) {
        case 1: bit_position = POWER_BIT; break;
        case 2: bit_position = OVERLOAD_BIT; break;
        case 3: bit_position = MAINTENANCE_BIT; break;
        default: 
            printf("Invalid flag choice!\n");
            return;
    }

    printf("What action?\n");
    printf("1. Set to 1 (ON/Yes)\n");
    printf("2. Clear to 0 (OFF/No)\n");
    scanf("%d", &action);


       if (action == 1)
       {
        // turn on
        grid[row][col] = grid[row][col] | (1 << bit_position);
        printf("Bit %d set to 1 at sector [%d][%d]\n", bit_position, row, col);
       }
      else if(action == 2){
        // Turn Grid Off
        grid[row][col] = grid[row][col] & ~(1 << bit_position);
        printf("Bit %d set to 0 at sector [%d][%d]\n", bit_position, row, col);
    }
    else{
        printf("Invalid Operation!");
    }
       

}

void QueryStatus(int grid[ROW][COL]){
      int row, col;
    
    printf("Enter sector coordinates to query (row col): ");
    scanf("%d %d", &row, &col);
    
    // coordinates
    if (row < 0 || row >= ROW || col < 0 || col >= COL) {
        printf("Invalid coordinates! Please use values between 0 and %d.\n", ROW-1);
        return;
    }
    
    int status = grid[row][col];
    
    // Extract individual bits
    int power_status = (status >> POWER_BIT) & 1;
    int overload_status = (status >> OVERLOAD_BIT) & 1;
    int maintenance_status = (status >> MAINTENANCE_BIT) & 1;
    
    printf("\n=== Sector [%d][%d] Status Report ===\n", row, col);
    printf("Binary Value: ");
    
    // binary representation 
    for (int i = 2; i >= 0; i--) {
        printf("%d", (status >> i) & 1);
    }
    printf("\n");
    
    printf("Power Status: %s\n", power_status ? "ON" : "OFF");
    printf("Overload Warning: %s\n", overload_status ? "OVERLOADED" : "Normal");
    printf("Maintenance Required: %s\n", maintenance_status ? "YES" : "NO");
    printf("===================================\n");

}

void SystemDiagnostic(int grid[ROW][COL]){
    int overload_count = 0;
    int maintenance_count = 0;
    
    printf("\nRunning System Diagnostic...\n");
    
    // Scan grid
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            int status = grid[i][j];
            
            // overload bit
            if ((status >> OVERLOAD_BIT) & 1) {
                overload_count++;
            }
            
            // maintenance bit
            if ((status >> MAINTENANCE_BIT) & 1) {
                maintenance_count++;
            }
        }
    }
    
    printf("=== Diagnostic Results ===\n");
    printf("Total sectors overloaded: %d\n", overload_count);
    printf("Total sectors requiring maintenance: %d\n", maintenance_count);
    printf("Total sectors Report: %d\n", ROW * COL);
    printf("==========================\n");

}

int main(){
    int operation;
    int grid[ROW][COL] = {0};
    while(1){
    printf("=== Menu ===\n");
    printf("Which Operation to perform?\n1.Update Sector Status\n2.Query Sector Status\n3.Run System Diagnostic\n4. Exit\n");
    scanf("%d", &operation);

    switch(operation){
    case 1:
    UpdateStatus(grid);
    break;
    case 2:
    QueryStatus(grid);
    break;
    case 3:
    SystemDiagnostic(grid);
    break;
    case 4:
    printf("Goodbye!");
    return 0;
    default:
    printf("Invalid Operation");
    break;
    }
}
}
