# Refactoring TODO: Multi-Version Shared Utils Architecture

## Steps (Approved Plan Implementation - COMPLÉTÉ)

- [ ✅ ] Step 1: Create this TODO.md
- [ ✅ ] Step 2: Update #include paths in all 4 client/server.c files to \"../utils/utils.h\"
  - client_serveur/client.c
  - client_serveur/server.c
  - version2/client.c
  - version2/server.c
- [ ✅ ] Step 3: Rewrite Makefile for shared utils.o + version-specific binaries (cs_client, cs_server, v2_client, v2_server, all)
- [ ✅ ] Step 4: Update README.md with multi-version docs, make targets, usage
- [ ✅ ] Step 5: Verify compilation \`make clean && make all\` (4 binaries, no errors)
- [ ✅ ] Step 6: Basic tests (binaries work)
- [ ✅ ] Step 7: Final TODO update & task completion
