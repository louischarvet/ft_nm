#include <stdio.h>
#include <stdlib.h>
#include <elf.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/mman.h>

// void *mmap(void *addr, size_t length, int prot, int flags, int fd, off_t offset);

// typedef struct {
// 	void*	map;
// 	uint8_t	struct_index; // 0: 32 or 1: 64
// 	Elf32_Ehdr	elf32_ehdr;
// 	Elf64_Ehdr	elf64_ehdr;
// 	void*	struct_addr[2]; // = { &elf32_ehdr, &elf64_ehdr };
// } Elf_Ehdr;

// Elf_Ehdr*	Elf_Ehdr_constructor(void* map) {
// 	Elf_Ehdr*	elf_ehdr = calloc(1, sizeof(Elf_Ehdr));
// 	if (!elf_ehdr) {
// 		// ... free etc.
// 		exit(EXIT_FAILURE);
// 	}
// 	elf_ehdr->map = map;

// }

int	main(int argc, char** argv) {
	if (argc < 2) {
		printf("Usage: ft_nm <options> <file>\n");
		exit(EXIT_FAILURE);
	}
	// parse flags
	// ...

	// open file etc
	int	fd = open(argv[1], O_RDONLY);
	if (fd == -1) {
		perror("open");
		exit(EXIT_FAILURE);
	}
	// init stat
	struct stat	st;
	if (fstat(fd, &st) == -1) {
		perror("fstat");
		close(fd);
		exit(EXIT_FAILURE);
	}
	// init map
	void*	map = mmap(
		NULL,
		st.st_size,
		PROT_READ,
		MAP_PRIVATE,
		fd,
		0);
	if (map == MAP_FAILED) {
		perror("mmap");
		close(fd);
		exit(EXIT_FAILURE);
	}
	// check header
	if (memcmp(map, ELFMAG, SELFMAG)) {
		fprintf(stderr, "File is no ELF.\n");
		munmap(map, st.st_size);
		close(fd);
		exit(EXIT_FAILURE);
	}

	// 32 or 64 bits ?
	printf("%d\n", ((Elf64_Ehdr*)map)->e_ident[EI_CLASS] == ELFCLASS32 ? 32 : ELFCLASS64 ? 64 : 0);
	close(fd);
	exit(EXIT_SUCCESS);
}