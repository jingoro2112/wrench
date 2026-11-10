/*~ ~*/

var gCompare = 5;

function check( label, condition )
{
	if ( !condition )
	{
		println( label );
	}
}

function testMixedComparisons()
{
	var n = 5;
	check( "compare > result", n > 2.5 );
	check( "compare > preserves int", n == 5 );
	check( "compare < result", n < 5.5 );
	check( "compare < preserves int", n == 5 );
	check( "compare >= result", n >= 4.5 );
	check( "compare >= preserves int", n == 5 );
	check( "compare <= result", n <= 5.5 );
	check( "compare <= preserves int", n == 5 );

	check( "global compare result", ::gCompare > 2.5 );
	check( "global compare preserves int", ::gCompare == 5 );

	var iterations = 0;
	for ( var m = 10; m > 6.5; --m )
	{
		++iterations;
	}
	check( "mixed comparison loop", iterations == 4 );
}

function testContainerCompoundAssignments()
{
	var a[] = { 20 };
	var i = 5;
	var addResult = (a[0] += i);
	check( "array += value", a[0] == 25 );
	check( "array += result", addResult == 25 );
	check( "array += rhs", i == 5 );
	a[0] -= i;
	check( "array -= value", a[0] == 20 );
	check( "array -= rhs", i == 5 );
	a[0] *= i;
	check( "array *= value", a[0] == 100 );
	check( "array *= rhs", i == 5 );
	a[0] /= i;
	check( "array /= value", a[0] == 20 );
	check( "array /= rhs", i == 5 );
	a[0] %= i;
	check( "array %= value", a[0] == 0 );
	check( "array %= rhs", i == 5 );
	a[0] = 12;
	a[0] |= i;
	check( "array |= value", a[0] == 13 );
	check( "array |= rhs", i == 5 );
	a[0] &= i;
	check( "array &= value", a[0] == 5 );
	check( "array &= rhs", i == 5 );
	a[0] ^= i;
	check( "array ^= value", a[0] == 0 );
	check( "array ^= rhs", i == 5 );
	var shift = 2;
	a[0] = 3;
	a[0] <<= shift;
	check( "array <<= value", a[0] == 12 );
	check( "array <<= rhs", shift == 2 );
	a[0] >>= shift;
	check( "array >>= value", a[0] == 3 );
	check( "array >>= rhs", shift == 2 );

	var h = { "v":20 };
	h.v += i;
	check( "hash += value", h.v == 25 );
	check( "hash += rhs", i == 5 );
	h.v -= i;
	check( "hash -= value", h.v == 20 );
	check( "hash -= rhs", i == 5 );
	h.v *= i;
	check( "hash *= value", h.v == 100 );
	check( "hash *= rhs", i == 5 );
	h.v /= i;
	check( "hash /= value", h.v == 20 );
	check( "hash /= rhs", i == 5 );
}

function testHashBehavior()
{
	var removed = { "a":"old", "b":2 };
	removed._remove( "a" );
	check( "removed key absent", !removed._exists("a") );
	check( "removed value cleared", removed["a"] == 0 );

	var collision = {:};
	collision[1] = 10;
	collision[3] = 30;
	collision._remove( 1 );
	collision[3] = 31;
	check( "collision replacement count", collision._count == 1 );
	check( "collision replacement value", collision[3] == 31 );

	var missing = { "real":1 };
	var value = missing["not there"];
	check( "missing value", value == 0 );

	var many = {:};
	for ( var i = 0; i < 201; ++i )
	{
		many[i] = i;
	}
	check( "hash growth count", many._count == 201 );
	for ( var i = 0; i < 201; ++i )
	{
		check( "hash growth value", many[i] == i );
	}
}

function testIndicesAndStrings()
{
	var a[] = { 10, 20, 30 };
	var f = 1.0;
	check( "float index", a[f] == 20 );

	var count = a._count;
	check( "negative index value", a[-2] == 0 );
	check( "negative index size", a._count == count );
	a[-2] = 99;
	check( "negative index assignment size", a._count == count );
	check( "negative index assignment value", a[0] == 10 );

	var s = "abc";
	s[0] = 120;
	check( "string element assignment", s == "xbc" );
}

testMixedComparisons();
testContainerCompoundAssignments();
testHashBehavior();
testIndicesAndStrings();
