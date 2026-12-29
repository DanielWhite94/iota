#define A B[t
#define F for(

c[9], // Input word, four characters per int, so a move such as e2e4 is one int.
B['~~'], // Indexed by the text of a square: file+rank*256. Off-board is 0 and empty is 1.
S, E, G, H;

D(e) {
	// Each step character is the step modulo 516, and has bit n set if piece type n can use it.
	int f, t, *j=L"x擉淘㽻㵹Ԇ萆؇Ѕ", d=0, m, v, b, k;
	F ;d=d>0 ? -d : *++j%516;) // Loop over move steps, in both directions.
		F f=2e4;--f/d;) // Loop over squares looking for pieces, stopping before f+d is negative.
			// Loop over destination squares in this direction, until off-board or friendly capture.
			F m=B[t=f];*j>>m%8 & (m & -(v=A+=d]) & S && m%4 | // Pawns also need:
					// Diagonal with capture, or straight without? The right side is 0 for diagonal
					// steps, 1 for straight ones, and more than 1 for steps in the wrong direction.
					// Also sets b to the victim's square if this is an en-passent capture, else 1.
					v == (b= m%4 | t-e ? 1 : G) == (S+1 & d%43));

					// Stop (by clearing the colour bits of m) if we hit a piece or are a non-slider,
					// except for an unmoved pawn's first step. When reading a move everything may
					// slide, to allow castling, as we only accept the move which was sent.
					m*= (m%8>4 | t%770<m | *c>3e4)/v)

				// Make move.
				A]= m%4 | t/50%9 ? m%64 : c[1]%7^m, // Promotion?
				B[f]=B[b]=1, // If en-passent capture, remove victim pawn.
				S^=48,
				k=f|t<<16,

				// Is this not the move we want? On 'go' we want any which does not leave us in check.
				(*c-'og' ? *c-k : e ? D(H=0), H&8 ||
					!printf("bestmove %.4s%c\n", &k, A]-m&7?98:9) : 1) ?

				// Undo move.
				B[b]=4|S, // If en-passent capture, replace victim pawn.
				S^=48,
				B[f]=m,
				H|=A]=v : // Collect captures, to see if the king was one.

				// Keep move. Clearing e stops 'go' from finding another.
				(e=0,
				G=t,E= f+t>>m/64, // Set ep-target square if double pawn move.
				m&8 && t-f-d ? A-d]=m-4,A+d-!~d]=1 : 0); // If castling also move rook.
}

main() {
	F ;~scanf("%s",c); // Loop, grabbing one word at a time.
			*c-'icu' ? *c-'ersi' ? D(E) : // Try every other word as a move.
				puts("readyok") : // Reply to 'isready'.
				puts("id name i\nid author D\nuciok"), // Reply to 'uci'.
			fflush(*c=0)) // Flush output.
		if(*c>18e8) F E=64;E--;) // Reset board to start position on 'startpos'.
			B[E+E/8*248+'1a']= E/16%3 ? 1 : "'\"%&+%\"'d"[E/8%7 ? 8 : E%8]-(S=~E&16);
}
