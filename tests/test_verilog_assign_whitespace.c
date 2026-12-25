#include <stdio.h>
#include "netgen.h"

int main(int argc, char **argv)
{
    int fnum = -1, i, failed = 0;
    struct nlist *cell;
    struct objlist *ground, *power;
    char *ports[] = {"uo_out[0]", "uo_out[1]", "uo_out[2]", "uo_out[3]", "uo_out[4]", "uo_out[5]"};
    if (argc != 2) return 2;
    Initialize();
    if (ReadVerilog(argv[1], &fnum) == NULL || fnum < 0) return 2;
    cell = LookupCellFile("top", fnum);
    if (cell == NULL) return 2;
    ground = LookupObject("VGND", cell);
    power = LookupObject("VPWR", cell);
    if (!ground || !power || ground->node == power->node) {
        fprintf(stderr, "FAIL: missing or merged supply nets: VGND=%d VPWR=%d\n",
                ground ? ground->node : -999, power ? power->node : -999);
        return 1;
    }
    for (i = 0; i < 6; ++i) {
        struct objlist *port = LookupObject(ports[i], cell);
        const struct objlist *want = i % 2 ? power : ground;
        if (!port || port->node != want->node) {
            fprintf(stderr, "FAIL: %s node=%d expected %s node=%d\n",
                    ports[i], port ? port->node : -999, want->name, want->node);
            failed++;
        }
    }
    {
        struct objlist *plain = LookupObject("plain", cell);
        if (!plain || plain->node != power->node) {
            fprintf(stderr, "FAIL: scalar assignment connectivity\n");
            failed++;
        }
    }
    if (failed) return 1;
    puts("PASS: whitespace bit-select connectivity and unspaced control");
    return 0;
}
