CC = gcc
AR = ar

CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror -O2
PICFLAGS = -fPIC

BUILD = build
OBJ = $(BUILD)/obj
LIB = $(BUILD)/lib
BIN = $(BUILD)/bin
TEST = $(BUILD)/test

LIBS = mathutil strutil fileutil timeutil logger
UTILS = calc fileinfo wordcount tempconv dirsize new_ls new_cat new_grep new_wc
TESTS = mathutil strutil fileutil timeutil loggerutil

.PHONY: all clean test smoke-test

all: $(addprefix $(BIN)/,$(UTILS)) \
     $(foreach L,$(LIBS),$(LIB)/lib$(L).a $(LIB)/lib$(L).so)

#$(OBJ)/%.o:
#	mkdir -p $(OBJ)
#	$(CC) $(CFLAGS) $(PICFLAGS) \
#	    -Ilibraries/$*/include \
#	    -c libraries/$*/src/$*.c \
#	    -o $@

define OBJECT_RULE
$(OBJ)/$(1).o: libraries/$(1)/src/$(1).c libraries/$(1)/include/$(1).h
	mkdir -p $(OBJ)
	$$(CC) $$(CFLAGS) $$(PICFLAGS) -Ilibraries/$(1)/include -c $$< -o $$@
endef

$(foreach L,$(LIBS),$(eval $(call OBJECT_RULE,$(L))))

define LIBRARY_RULES
$(LIB)/lib$(1).a: $(OBJ)/$(1).o
	mkdir -p $(LIB)
	$(AR) rcs $$@ $$^

$(LIB)/lib$(1).so: $(OBJ)/$(1).o
	mkdir -p $(LIB)
	$(CC) -shared -o $$@ $$^
endef

$(foreach L,$(LIBS),$(eval $(call LIBRARY_RULES,$(L))))

$(BIN)/calc: utilities/calc/main.c $(LIB)/libmathutil.so
	mkdir -p $(BIN)
	$(CC) $(CFLAGS) -Ilibraries/mathutil/include $< -L$(LIB) -Wl,-rpath,'$$ORIGIN/../lib' -lmathutil -o $@

$(BIN)/fileinfo: utilities/fileinfo/main.c $(LIB)/libfileutil.so $(LIB)/libtimeutil.so
	mkdir -p $(BIN)
	$(CC) $(CFLAGS) -Ilibraries/fileutil/include -Ilibraries/timeutil/include $< -L$(LIB) -Wl,-rpath,'$$ORIGIN/../lib' -lfileutil -ltimeutil -o $@

$(BIN)/wordcount: utilities/wordcount/main.c $(LIB)/libfileutil.so
	mkdir -p $(BIN)
	$(CC) $(CFLAGS) -Ilibraries/fileutil/include $< -L$(LIB) -Wl,-rpath,'$$ORIGIN/../lib' -lfileutil -o $@

$(BIN)/tempconv: utilities/tempconv/main.c $(LIB)/libmathutil.so
	mkdir -p $(BIN)
	$(CC) $(CFLAGS) -Ilibraries/mathutil/include $< -L$(LIB) -Wl,-rpath,'$$ORIGIN/../lib' -lmathutil -o $@

$(BIN)/dirsize: utilities/dirsize/main.c $(LIB)/liblogger.so
	mkdir -p $(BIN)
	$(CC) $(CFLAGS) -Ilibraries/logger/include $< -L$(LIB) -Wl,-rpath,'$$ORIGIN/../lib' -llogger -o $@

$(BIN)/new_ls: utilities/new_ls/main.c
	$(CC) $(CFLAGS) $< -o $@

$(BIN)/new_wc: utilities/new_wc/main.c
	$(CC) $(CFLAGS) $< -o $@

$(BIN)/new_cat: utilities/new_cat/main.c
	$(CC) $(CFLAGS) $< -o $@

$(BIN)/new_grep: utilities/new_grep/main.c
	$(CC) $(CFLAGS) $< -o $@

$(TEST)/test_mathutil: libraries/mathutil/tests/test_mathutil.c $(LIB)/libmathutil.a
	mkdir -p $(TEST)
	$(CC) $(CFLAGS) -Ilibraries/mathutil/include $< $(LIB)/libmathutil.a -lm -o $@

$(TEST)/test_strutil: libraries/strutil/tests/test_strutil.c $(LIB)/libstrutil.a
	mkdir -p $(TEST)
	$(CC) $(CFLAGS) -Ilibraries/strutil/include $< $(LIB)/libstrutil.a -o $@

$(TEST)/test_fileutil: libraries/fileutil/tests/test_fileutil.c $(LIB)/libfileutil.a
	mkdir -p $(TEST)
	$(CC) $(CFLAGS) -Ilibraries/fileutil/include $< $(LIB)/libfileutil.a -o $@

$(TEST)/test_timeutil: libraries/timeutil/tests/test_timeutil.c $(LIB)/libtimeutil.a
	mkdir -p $(TEST)
	$(CC) $(CFLAGS) -Ilibraries/timeutil/include $< $(LIB)/libtimeutil.a -o $@
$(TEST)/test_loggerutil: libraries/logger/tests/test_logger.c $(LIB)/liblogger.a
	mkdir -p $(TEST)
	$(CC) $(CFLAGS) -Ilibraries/logger/include $< $(LIB)/liblogger.a -o $@

test: $(addprefix $(TEST)/test_,$(TESTS))
	@set -e; for t in $^; do ./$$t; done

smoke-test: all
	./$(BIN)/calc add 10 20
	./$(BIN)/tempconv c2f 25
	./$(BIN)/fileinfo Makefile
	./$(BIN)/wordcount Makefile
	./$(BIN)/dirsize .

clean:
	rm -rf $(BUILD)
