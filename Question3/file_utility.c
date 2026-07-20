#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#define FILENAME "employees.dat"
typedef struct { int id; char name[50]; float salary; } Employee;

void write_records(Employee *emps, int count) {
    int fd = open(FILENAME, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    for (int i = 0; i < count; i++) write(fd, &emps[i], sizeof(Employee));
    close(fd);
}

void update_record(int record_num, Employee new_data) {
    int fd = open(FILENAME, O_WRONLY);
    lseek(fd, (off_t)record_num * sizeof(Employee), SEEK_SET);
    write(fd, &new_data, sizeof(Employee));
    close(fd);
}

void read_record(int record_num) {
    int fd = open(FILENAME, O_RDONLY);
    Employee e;
    lseek(fd, (off_t)record_num * sizeof(Employee), SEEK_SET);
    read(fd, &e, sizeof(Employee));
    close(fd);
    printf("#%d -> ID:%d Name:%s Salary:%.2f\n", record_num, e.id, e.name, e.salary);
}

int main() {
    Employee emps[3] = {{1,"Alice",55000.0},{2,"Bob",48000.0},{3,"Carol",62000.0}};
    write_records(emps, 3);
    printf("-- Random access: jump straight to record 2 --\n");
    read_record(2);
    printf("-- Update record 1 (Bob) --\n");
    Employee bob = {2, "Bob-Updated", 52000.0};
    update_record(1, bob);
    printf("-- Verify: only record 1 changed --\n");
    read_record(0); read_record(1); read_record(2);
    return 0;
}
