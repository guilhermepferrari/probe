/* cli.h - Input Layer headers
* - Uses argp
* - Validates input
* - Produces a clean struct
*/
/* data structures ...................................................*/
typedef struct probe_args {
    char *protocol;
    char *host;
    int port;
} probe_args;

/* functions prototypes ............................................. */ 
probe_args read_args(int argc, char *argv[]);
void raise_help();
int validate_protocol(char *protocol);
