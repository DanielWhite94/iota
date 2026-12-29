#define A B[t
#define F for(

c[9], // Input word, four characters per int, so a move such as e2e4 is one int.
B['~~'], // Indexed by the text of a square: file+rank*256. Off-board is 0 and empty is 1.
S, E, G, H;

D(e) {
	// Each step character is the step modulo 516, and has bit n set if piece type n can use it.
	int f, t, *j=L"x擉淘㽻㵹Ԇ萆؇Ѕ", d=0, m, v, b, k;
	F ;d=d>0 ? -d : *++j%516;) // Loop over move steps, in both directions.
		F f=2e4;--f;) // Loop over squares looking for pieces.
			// Loop over destination squares in this direction, until off-board or friendly capture.
			F m=B[t=f];*j>>m%8 & (m&S && -(v=A+=d]) & S && m%4 | // Pawns also need:
					d>0==S<33 & // Right direction?
					// Diagonal with capture, or straight without? (tests the lowest bit)
					// Also sets b to the victim's square if this is an en-passent capture, else 1.
					d+(v == (b= m%4 | t-e ? 1 : G)));

					// Stop (by clearing the colour bits of m) if we hit a piece or are a non-slider,
					// but also check for special cases of castling or double initial pawn move.
					m*= *c>>16==t+d || v<2 && m%8>4 | m>127 & t-f==d)

				// Make move.
				A]= m%4 | t/256%7 ? m%128 : c[1]%7^m, // Promotion?
				B[f]=B[b]=1, // If en-passent capture, remove victim pawn.
				S^=96,
				k=f|t<<16,

				// Is this not the move we want? On 'go' we want any which does not leave us in check.
				(*c-'og' ? *c-k : e ? D(H=0), H&8 ||
					!printf("bestmove %.4s%c\n", &k, A]-m&7?98:9) : 1) ?

				// Undo move.
				B[b]=4|S, // If en-passent capture, replace victim pawn.
				S^=96,
				B[f]=m,
				H|=A]=v : // Collect captures, to see if the king was one.

				// Keep move. Clearing e stops 'go' from finding another.
				(e=0,
				G=t,E= f+t>>m/128, // Set ep-target square if double pawn move.
				m&8 && t-f-d ? A-d]=m-4,A+d-!~d]=1 : 0); // If castling also move rook.
}

main() {
	F ;~scanf("%s",c); // Loop, grabbing one word at a time.
			*c-'icu' ? *c-'ersi' ? D(E) : // Try every other word as a move.
				puts("readyok") : // Reply to 'isready'.
				puts("id name i\nid author D\nuciok"), // Reply to 'uci'.
			fflush(*c=0)) // Flush output.
		if(*c>18e8) F E=64;E--;) // Reset board to start position on 'startpos'.
			B[E+E/8*248+'1a']= E+16&32 ? 1 : (E/8%7 ? 196 : "GBEFKEBG"[E%56])-(S=~E&32);
}
