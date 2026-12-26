#ifndef __RANDOM_SEQUENCE_H__
#define __RANDOM_SEQUENCE_H__


class RandomSequenceOfUnique
{
private:
    unsigned int m_index;
    unsigned int m_intermediateOffset;

    static unsigned int permuteQPR(unsigned int x)
    {
        static const unsigned int prime = 4294967291u;
        // Branchless reduction modulo prime = 2^32 - 5.
        // On AVX2/AVX-512 targets, folding 2^32 == 5 (mod prime) avoids 128-bit
        // Barrett multiplies and lets the compiler auto-vectorize caller loops.
#if defined(__AVX2__) || defined(__AVX512F__)
        unsigned long long sq = (unsigned long long) x * x;
        unsigned long long s1 = (sq & 0xffffffffull) + 5ull * (sq >> 32);
        unsigned long long s2 = (s1 & 0xffffffffull) + 5ull * (s1 >> 32);
        unsigned long long sub = (s2 >= prime) ? (unsigned long long) prime : 0ull;
        unsigned int residue = (unsigned int) (s2 - sub);
#else
        unsigned int residue = (unsigned int) (((unsigned long long) x * x) % prime);
#endif
        unsigned int mapped = (x <= prime / 2) ? residue : (prime - residue);
        return (x >= prime) ? x : mapped;
    }

public:
    RandomSequenceOfUnique(unsigned int seedBase, unsigned int seedOffset)
    {
        m_index = permuteQPR(permuteQPR(seedBase) + 0x682f0161);
        m_intermediateOffset = permuteQPR(permuteQPR(seedOffset) + 0x46790905);
    }

    unsigned int next()
    {
        return permuteQPR((permuteQPR(m_index++) + m_intermediateOffset) ^ 0x5bf03635);
    }
};


#endif // __RANDOM_SEQUENCE_H__

