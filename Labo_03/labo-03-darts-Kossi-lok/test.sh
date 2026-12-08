#!/bin/bash

# Test success
testSuccess() {
    $EXEC 1 2 > /dev/null
    assertEquals "Exit status doit être 0 en cas de succès" 0 $?
}

# Test arguments
test0arg() {
    $EXEC > /dev/null
    assertEquals "Exit status doit être 1 si pas d'argument" 1 $?
}

test1arg() {
    $EXEC 1 > /dev/null
    assertEquals "Exit status doit être 1 si un argument" 1 $?
}

test1argBad() {
    $EXEC 0 foo > /dev/null
    assertEquals "Exit status doit être 2 si mauvaise lecture" 2 $?
    $EXEC foo 0 > /dev/null
    assertEquals "Exit status doit être 2 si mauvaise lecture" 2 $?
}

# Test zones
testZoneA() {
    assertEquals "Nombre de points incorrect" 100 $($EXEC 0 0)
    assertEquals "Nombre de points incorrect" 100 $($EXEC 0.12 0.5)
    assertEquals "Nombre de points incorrect" 100 $($EXEC 1 0)
    assertEquals "Nombre de points incorrect" 100 $($EXEC 0 1)
    assertEquals "Nombre de points incorrect" 100 $($EXEC 0.707 0.707)
}

testZoneB() {
    assertEquals "Nombre de points incorrect" 25 $($EXEC 0 1.001)
    assertEquals "Nombre de points incorrect" 25 $($EXEC 0 5)
    assertEquals "Nombre de points incorrect" 25 $($EXEC 1.001 0)
    assertEquals "Nombre de points incorrect" 25 $($EXEC 5 0)
    assertEquals "Nombre de points incorrect" 25 $($EXEC 1.1 1.36)
}

testZoneC() {
    assertEquals "Nombre de points incorrect" 5 $($EXEC 0 5.0001)
    assertEquals "Nombre de points incorrect" 5 $($EXEC 5.001 0.001)
    assertEquals "Nombre de points incorrect" 5 $($EXEC 10.0 0)
    assertEquals "Nombre de points incorrect" 5 $($EXEC 6.042 7.968)
}

testZoneD() {
    assertEquals "Nombre de points incorrect" 0 $($EXEC 100 100)
    assertEquals "Nombre de points incorrect" 0 $($EXEC 0 100)
    assertEquals "Nombre de points incorrect" 0 $($EXEC 100 0)
    assertEquals "Nombre de points incorrect" 0 $($EXEC 100000000000 1234567891234567)
}

testCustomZoneA() {
    assertEquals "Nombre de points incorrect" 42 $($EXEC 0 0 42)
    assertEquals "Nombre de points incorrect" 42 $($EXEC 0.12 0.5 42)
    assertEquals "Nombre de points incorrect" 42 $($EXEC 1 0 42)
    assertEquals "Nombre de points incorrect" 42 $($EXEC 0 1 42)
    assertEquals "Nombre de points incorrect" 42 $($EXEC 0.707 0.707 42)

    assertEquals "Nombre de points incorrect" 25 $($EXEC 0 1.001 42)
    assertEquals "Nombre de points incorrect" 5 $($EXEC 0 5.0001 42)
}

testCustomZoneAB() {
    assertEquals "Nombre de points incorrect" 42 $($EXEC 0 1.001 32 42)
    assertEquals "Nombre de points incorrect" 42 $($EXEC 0 5 32 42)
    assertEquals "Nombre de points incorrect" 42 $($EXEC 1.001 0 32 42)
    assertEquals "Nombre de points incorrect" 42 $($EXEC 5 0 32 42)
    assertEquals "Nombre de points incorrect" 42 $($EXEC 1.1 1.36 32 42)

    assertEquals "Nombre de points incorrect" 32 $($EXEC 0 0 32 42)
    assertEquals "Nombre de points incorrect" 5 $($EXEC 6.042 7.968 32 42)
}

testCustomZoneABC() {
    assertEquals "Nombre de points incorrect" 3 $($EXEC 0 5.0001 1 2 3)
    assertEquals "Nombre de points incorrect" 3 $($EXEC 5.001 0.001 1 2 3)
    assertEquals "Nombre de points incorrect" 3 $($EXEC 10.0 0 1 2 3)
    assertEquals "Nombre de points incorrect" 3 $($EXEC 6.042 7.968 1 2 3)

    assertEquals "Nombre de points incorrect" 1 $($EXEC 1 0 1 2 3)
    assertEquals "Nombre de points incorrect" 2 $($EXEC 0 5 1 2 3)
    assertEquals "Nombre de points incorrect" 0 $($EXEC 100 100 1 2 3)
}

testCustomZoneABCD() {
    assertEquals "Nombre de points incorrect" 6 $($EXEC 100 100 9 8 7 6)
    assertEquals "Nombre de points incorrect" 6 $($EXEC 0 100  9 8 7 6)
    assertEquals "Nombre de points incorrect" 6 $($EXEC 100 0 9 8 7 6)
    assertEquals "Nombre de points incorrect" 6 $($EXEC 100000000000 1234567891234567 9 8 7 6)

    assertEquals "Nombre de points incorrect" 9 $($EXEC 1 0 9 8 7 6)
}

testVersion() {
    out=$($EXEC -v | grep -qP 'ersion')
    version=$?
    assertEquals "Version (-v) ne fonctionne pas" 0 $version

    if [ "$version" = "0" ]
    then
        out=$($EXEC -v | grep -qP '\w@\w')
        assertEquals "Pas d'email dans version (-v)" 0 $?
    fi
}

. shunit2
