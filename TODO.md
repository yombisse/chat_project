# TODO: Corrections Client-Serveur Version 1

## Plan Steps (Approved):
1. [x] Update utils.h: Add parse_port prototype, update init_addr signature.
2. [x] Update utils.c: Implement parse_port, update init_addr with memset/port param, add safe_recv/safe_close.
3. [x] Update client.c: Add argc/argv parsing, /quit handling, error checks, proper close.
4. [x] Update server.c: Add argc/argv parsing, /quit handling, error checks, proper closes.
5. [ ] Compile test: make clean && make
6. [ ] Manual test: Run server/client, test /quit, errors.
7. [ ] attempt_completion

**Current: Steps 1-4 complete. Proceeding to step 5 (compile test).**

