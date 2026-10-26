#!/usr/bin/env bash
# ============================================================================
# printftester.sh : compare ft_printf avec le printf original
# Conversions testees : c s p d i u x X %   (aucun flag)
#
# Usage :
#   ./printftester.sh                      # utilise ./libftprintf.a
#   ./printftester.sh libftprintf.a        # lib explicite
#   ./printftester.sh libftprintf.a libft/libft.a   # plusieurs libs
#   VALGRIND=1 ./printftester.sh           # + detection de leaks/erreurs
#
# Compare pour chaque test : la sortie (octet par octet, \0 inclus)
# et la valeur de retour.
# ============================================================================

if [ $# -eq 0 ]; then
	LIBS=(./libftprintf.a)
else
	LIBS=("$@")
fi

CC=${CC:-cc}
TMP=$(mktemp -d /tmp/printftester.XXXXXX)
trap 'rm -rf "$TMP"' EXIT

G='\033[32m'; R='\033[31m'; Y='\033[33m'; B='\033[1m'; N='\033[0m'

# ----------------------------------------------------------------------------
# Liste des tests : un test par ligne = les arguments passes a printf/ft_printf
# (ajoute les tiens ici, en C valide)
# ----------------------------------------------------------------------------
read -r -d '' TESTS <<'EOF'
"hello world"
""
"no conversion at all\n"
"%c", 'a'
"%c", 'Z'
"%c", '0'
"%c", ' '
"%c", '\n'
"%c", 0
"%c", 255
"%c%c%c", 'a', 'b', 'c'
"[%c]", 0
"%c %c %c", 0, 'x', 0
"%s", "hello"
"%s", ""
"%s", (char *)NULL
"[%s]", (char *)NULL
"%s %s", "foo", "bar"
"%s%s%s", "a", "", "b"
"%s", "a string with\ttabs and\nnewlines"
"%s", "Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua."
"%p", (void *)0
"%p", (void *)1
"%p", (void *)16
"%p", (void *)0x1234
"%p", (void *)0xdeadbeef
"%p", (void *)-1
"%p", (void *)LONG_MAX
"%p", (void *)LONG_MIN
"%p", (void *)ULONG_MAX
"%p %p", (void *)0, (void *)0
"%p %p", (void *)LONG_MIN, (void *)LONG_MAX
"%d", 0
"%d", 1
"%d", -1
"%d", 42
"%d", -42
"%d", 100000
"%d", INT_MAX
"%d", INT_MIN
"%d", INT_MAX - 1
"%d", INT_MIN + 1
"%d %d %d", 1, -2, 3
"%i", 0
"%i", 42
"%i", -42
"%i", INT_MAX
"%i", INT_MIN
"%i", 2147483647
"%i", -2147483648
"%u", 0
"%u", 1
"%u", 42
"%u", -1
"%u", UINT_MAX
"%u", UINT_MAX - 1
"%u", INT_MAX
"%u", INT_MIN
"%u", 4294967295u
"%x", 0
"%x", 1
"%x", 9
"%x", 10
"%x", 15
"%x", 16
"%x", 255
"%x", 4096
"%x", 0xdeadbeef
"%x", -1
"%x", INT_MAX
"%x", INT_MIN
"%x", UINT_MAX
"%X", 0
"%X", 10
"%X", 15
"%X", 255
"%X", 0xdeadbeef
"%X", -1
"%X", INT_MAX
"%X", INT_MIN
"%X", UINT_MAX
"%%"
"%%%%"
"%%%%%%"
"100%%"
"%%d"
"%% %% %%"
"%c%%%c", 'a', 'b'
"%d%%", 50
"%%%s%%", "mid"
"%c %s %p %d %i %u %x %X %%", 'a', "str", (void *)0x42, -42, 42, 42u, 255, 255
"%X %x", 0xABCDEF, 0xabcdef
"%d%d%d%d", 1, 2, 3, 4
"%s%c%s", "ab", 0, "cd"
"%u%u", UINT_MAX, 0
"a%cb%sc%pd%de%if%ug%xh%Xi%%j", 'x', "y", (void *)0, 1, 2, 3, 4, 5
"Hello %s, you are %d years old (0x%x)\n", "Nicolas", 42, 42
"%s %s %s %s %s", "1", "2", "3", "4", "5"
"%c%c%c%c%c%c%c%c%c%c", '0', '1', '2', '3', '4', '5', '6', '7', '8', '9'
EOF

# ----------------------------------------------------------------------------
# Generation du harness C : un fonction par test, un dispatcher par index
# ----------------------------------------------------------------------------
HARNESS="$TMP/harness.c"
{
	echo '#include <stdio.h>'
	echo '#include <stdlib.h>'
	echo '#include <string.h>'
	echo '#include <limits.h>'
	echo 'int ft_printf(const char *, ...);'
	i=0
	while IFS= read -r line; do
		[ -z "$line" ] && continue
		echo "static int t$i(int ft) { return ft ? ft_printf($line) : printf($line); }"
		i=$((i + 1))
	done <<< "$TESTS"
	COUNT=$i
	echo 'static int (*g_tests[])(int) = {'
	for ((i = 0; i < COUNT; i++)); do echo "	t$i,"; done
	echo '};'
	cat <<'EOF'
int main(int ac, char **av)
{
	int	ft;
	int	idx;
	int	ret;

	if (ac < 3)
		return (2);
	ft = !strcmp(av[1], "ft");
	idx = atoi(av[2]);
	ret = g_tests[idx](ft);
	fflush(stdout);
	fprintf(stderr, "%d", ret);
	return (0);
}
EOF
} > "$HARNESS"

# ----------------------------------------------------------------------------
# Compilation
# ----------------------------------------------------------------------------
for lib in "${LIBS[@]}"; do
	if [ ! -f "$lib" ]; then
		echo -e "${R}Lib introuvable : $lib${N} (fais un make avant, ou passe le chemin en argument)"
		exit 1
	fi
done

if ! $CC -w -o "$TMP/runner" "$HARNESS" "${LIBS[@]}" 2> "$TMP/cc.log"; then
	echo -e "${R}Erreur de compilation / link :${N}"
	cat "$TMP/cc.log"
	exit 1
fi

# ----------------------------------------------------------------------------
# Execution
# ----------------------------------------------------------------------------
run() # $1 = ft|std  $2 = index  -> $TMP/$1.out  $TMP/$1.ret  ; echo exit code
{
	local mode=$1 idx=$2 rc
	if [ "$mode" = "ft" ] && [ -n "$VALGRIND" ]; then
		timeout 10 valgrind -q --leak-check=full --error-exitcode=42 \
			--log-file="$TMP/vg.log" "$TMP/runner" ft "$idx" \
			> "$TMP/ft.out" 2> "$TMP/ft.ret"
	else
		timeout 5 "$TMP/runner" "$mode" "$idx" \
			> "$TMP/$mode.out" 2> "$TMP/$mode.ret"
	fi
	rc=$?
	echo $rc
}

show() # affiche un fichier de facon lisible (\0 et non imprimables visibles)
{
	cat -v "$1" | sed 's/$/$/' | head -c 400
}

pass=0
fail=0
i=0
while IFS= read -r line; do
	[ -z "$line" ] && continue
	rc_std=$(run std $i)
	rc_ft=$(run ft $i)
	ok=1
	reason=""

	if [ "$rc_ft" -eq 124 ]; then
		ok=0; reason="TIMEOUT (boucle infinie ?)"
	elif [ "$rc_ft" -eq 42 ]; then
		ok=0; reason="VALGRIND : leak ou erreur memoire"
	elif [ "$rc_ft" -ge 128 ]; then
		ok=0; reason="CRASH (signal $((rc_ft - 128)))"
	else
		if ! cmp -s "$TMP/std.out" "$TMP/ft.out"; then
			ok=0; reason="sortie differente"
		fi
		if ! cmp -s "$TMP/std.ret" "$TMP/ft.ret"; then
			ok=0
			[ -n "$reason" ] && reason="$reason + "
			reason="${reason}retour different"
		fi
	fi

	if [ $ok -eq 1 ]; then
		pass=$((pass + 1))
		printf "${G}[OK]${N}  %3d  printf(%s)\n" "$i" "$line"
	else
		fail=$((fail + 1))
		printf "${R}[KO]${N}  %3d  printf(%s)\n" "$i" "$line"
		echo -e "      ${Y}$reason${N}"
		echo -e "      attendu : $(show "$TMP/std.out")   (ret=$(cat "$TMP/std.ret"))"
		echo -e "      obtenu  : $(show "$TMP/ft.out")   (ret=$(cat "$TMP/ft.ret"))"
		if [ -n "$VALGRIND" ] && [ "$rc_ft" -eq 42 ]; then
			sed 's/^/      vg: /' "$TMP/vg.log" | head -n 15
		fi
	fi
	i=$((i + 1))
done <<< "$TESTS"

# ----------------------------------------------------------------------------
# Bilan
# ----------------------------------------------------------------------------
echo
echo -e "${B}Resultat : ${G}$pass OK${N}${B} / ${R}$fail KO${N}${B} sur $((pass + fail)) tests${N}"
[ $fail -eq 0 ] && exit 0 || exit 1
