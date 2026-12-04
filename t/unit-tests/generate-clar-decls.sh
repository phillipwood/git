#!/bin/sh

if test $# -ne 2
then
	echo "USAGE: $0 <SOURCE-FILE> <OUTPUT-FILE>" 2>&1
	exit 1
fi

INPUT="$1"
STAMP="$2"
OUTPUT="${STAMP%.stamp}"
OUTPUT_TMP="$OUTPUT.tmp"
suite_name="${INPUT##*/}"
suite_name=${suite_name%.c}
suite_name=${suite_name#u-}
suite_name=$(echo "$suite_name" | tr '-' '_')
include_guard=u_${suite_name}_h
if test "${INPUT%/*}" = "${OUTPUT%/*}"
then
	# In-tree build: the generated header is in the same directory
	# as the unit test header.
	unit_test_h="unit-test.h"
else
	# Out-of-tree build, include unit test header relative to t/
	unit_test_h="unit-tests/unit-test.h"
fi

{
	echo "/* This header is automatically generated, do not edit it. */"
	echo "#ifndef ${include_guard}"
	echo "#define ${include_guard}"
	echo "#include \"${unit_test_h}\""
	sed -ne "s/^\(void test_${suite_name}__[a-zA-Z_0-9][a-zA-Z_0-9]*(void)\)$/extern \1;/p" "$INPUT" ||
		exit 1
	echo "#endif /* ${include_guard} */"
} >"$OUTPUT_TMP"
if test -f "$OUTPUT" && cmp "$OUTPUT_TMP" "$OUTPUT"
then
	rm "$OUTPUT_TMP"
else
	mv "$OUTPUT_TMP" "$OUTPUT"
fi &&
echo "Do not edit or remove this file" >"$STAMP"
