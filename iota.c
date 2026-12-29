#define A B[t
#define F ;for(
#define I ;if(
#define K )break;
#define R return

c[9], // Input word, four characters per int, so a move such as e2e4 is one int.
*T=L"AIIKDCL@BY@LCĳĲĴ3ıĵȲȴ3ĲĴ4ĳ3", // Step list indices (types 0-4 and 7), overlapping board setup data (from 5), then step lists (subtract 51).
B[99999], // Indexed by the text of a square: file+rank*256. Off-board is 0 and empty is 1.
E, S, G, i;

D(e) {
	int f=2e4,t, j, d=0, m, v, b, k
	F ;--f;) { // Loop over squares looking for pieces.
		F j=T[(m=B[f])&7]-51;d=d>0 ? -d : T[j++]-51;) { // Loop over move steps for this piece.
			F t=f;m&S;) { // Loop over destination squares in this direction.
				// Illegal square or friendly capture?
				I b=!(v=A+=d]) || v&S K

				// Special pawn logic.
				I m%8>6)	{
					I d>0 ^ S<33 | // Bad direction?
					   !(v-1 | t==e) ^ ~d&1 // Diagonal without capture, or straight with?
						K

					I t==e) b=G; // Is this an en-passent capture?
				}

				// Other side left in check?
				I v&16)
					R 0;

				// Make move.
				A]= ~m%8 | t/256%7 ? m%128 : c[1]%13|S; // Promotion?
				B[f]=B[b]=1 // If en-passent capture, remove victim pawn.
				I m&16 && t-f-d)
					A-d]=3|S,A+d-(d<0)]=1; // If castling also move rook.
				S^=96;
				k=f|t<<16

				// Looking to make a move? (if our own move, make sure does not leave us in check)
				I *c-'og' ? *c==k : e && D(0) &&
					printf("bestmove %.4s%c\n", &k, A]-m&7?98:9))
					R G=t,E= m>>7 ? f+t>>1 : 9; // Set ep-target square if double pawn move.

				// Undo move.
				B[b]=15|S; // If en-passent capture, replace victim pawn.
				S^=96;
				B[f]=m;
				A]=v

				// Hit a piece or non-slider?
				// Also check for special cases of double initial pawn move or castling.
				I (v-1 | m&8) * (m<128 | t^f^256) && *c-k-d*65536 K
			}
		}
	}
	R 1;
}

main() {
	F ;~scanf("%s",c);fflush(*c=0)) { // Loop, grabbing one word at a time and flushing output.
		I *c=='icu') puts("id name i\nid author D\nuciok") // Reply to 'uci'.
		I *c=='ersi') puts("readyok") // Reply to 'isready'.
		F i=64;*c>18e8&&i--;) // Reset board to start position on 'startpos'.
			E=B[i+i/8*248+12641]= i<8 ? T[i+5]-(S=32) : i<16 ? 175 : i<48 ? 1 : i<56 ? 207 : T[i-51];
		D(E); // Try every word as a move.
	}
}
