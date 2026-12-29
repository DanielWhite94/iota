// Piece codes: 2 knight, 4 pawn, 5 bishop, 6 queen, 7 rook, 11 king.
// Plus 16 for white, 32 for black and 64 for a pawn which has not moved.
// So m%4 is 0 only for pawns, m%8>4 only for sliders, and m&8 is set only for kings.

c[9], // Input word, four characters per int, so a move such as e2e4 is one int.
B['~~'], // Indexed by the text of a square: file+rank*256. Off-board is 0 and empty is 1.
S, // Side to move (16 or 32).
E, // En passant target square.
G, // Where the last move landed, so the victim if en passant.
H; // All pieces captured while testing for check, combined.

D(e) {
	// Each step character is the step modulo 516, and has bit n set if piece type n can use it.
	int f, t, *j=L"x擉淘㽻㵹Ԇ萆؇Ѕ", d=0, m, v, b, k;
	for(;d=d>0 ? -d : *++j%516;) // Loop over move steps, in both directions.
		for(f=2e4;--f/d;) // Loop over squares looking for pieces, stopping before f+d is negative.
			// Loop over destination squares in this direction, until off-board or friendly capture.
			for(m=B[t=f];*j>>m%8 & (m & -(v=B[t+=d]) & S && m%4 | // Pawns also need:
					// Diagonal with capture, or straight without? The right side is 0 for diagonal
					// steps, 1 for straight ones, and more than 1 for steps in the wrong direction.
					// (255, 256 and 257 are 40, 41 and 42 modulo 43. These have bit 32 but not 16,
					// and the reverse when negated.)
					// Also sets b to the victim's square if this is an en passant capture, else 1.
					v == (b= m%4 | t-e ? 1 : G) == (S+1 & d%43));

					// Stop (by clearing the colour bits of m) if we hit a piece or are a non-slider,
					// except for an unmoved pawn's first step (t%770 is 61-70 on ranks 3 and 6, and
					// over 300 elsewhere). When reading a move everything may slide, to allow
					// castling, as we only accept the move which was sent.
					m*= (m%8>4 | t%770<m | *c>3e4)/v)

				// Make move.
				// (t/50%9 is 0 only on the first and last ranks)
				B[t]= m%4 | t/50%9 ? m%64 : c[1]%7^m, // Promotion?
				B[f]=B[b]=1, // If en passant capture, remove victim pawn.
				S^=48,
				k=f|t<<16,

				// Is this not the move we want? On 'go' we want any which does not leave us in check.
				(*c-'og' ? *c-k : e ? D(H=0), H&8 ||
					!printf("bestmove %.4s%c\n", &k, B[t]-m&7?98:9) : 1) ?

				// Undo move.
				B[b]=4|S, // If en passant capture, replace victim pawn.
				S^=48,
				B[f]=m,
				H|=B[t]=v : // Collect captures, to see if the king was one.

				// Keep move. Clearing e stops 'go' from finding another.
				(e=0,
				G=t,E= f+t>>m/64, // Set ep-target square if double pawn move.
				m&8 && t-f-d ? B[t-d]=m-4,B[t+d-!~d]=1 : 0); // If castling also move rook.
}

main() {
	for(;~scanf("%s",c); // Loop, grabbing one word at a time.
			*c-'icu' ? *c-'ersi' ? D(E) : // Try every other word as a move.
				puts("readyok") : // Reply to 'isready'.
				puts("id name i\nid author D\nuciok"), // Reply to 'uci'.
			fflush(*c=0)) // Flush output.
		if(*c>18e8) for(E=64;E--;) // Reset board to start position on 'startpos'.
			B[E+E/8*248+'1a']= E/16%3 ? 1 : "'\"%&+%\"'d"[E/8%7 ? 8 : E%8]-(S=~E&16);
}
