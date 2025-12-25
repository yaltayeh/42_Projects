import NextAuth from "next-auth"
import FortyTwo from "next-auth/providers/42-school"
import pb from "@/lib/pocketbase"
import { StudentsRecord } from "@/types/pocketbase-types";

declare const process: {
  env: {
    AUTH_42_SCHOOL_ID?: string;
    AUTH_42_SCHOOL_SECRET?: string;
  }
}

export const { handlers, signIn, signOut, auth } = NextAuth({
  providers: [
    FortyTwo({
      clientId: process.env.AUTH_42_SCHOOL_ID || "",
      clientSecret: process.env.AUTH_42_SCHOOL_SECRET || ""
    })
  ],
  callbacks: {
    async jwt({ token, account, profile }) {
      if (profile) {
        try {
          const student = await pb.collection<StudentsRecord>("students")
            .getFirstListItem(`email = '${profile.email}'`)
          if (account) {
            pb.collection("students")
              .update(student.id, {
                "account": account
              })
          }
          token.student_id = student.id
          token.role = student.role
        } catch {
          try {
            const student = await pb.collection<StudentsRecord>("students")
              .create({
                "account": account,
                "name": profile.usual_full_name,
                "email": profile.email,
                "username": profile.login,
                "image": (profile.image && typeof profile.image === "object" && "link" in profile.image)
                  ? (profile.image as { link?: string }).link
                  : undefined,
                "role": "Student",
              })
            token.student_id = student.id
            token.role = student.role
          } catch {
            token.role = "Student"
          }
        }
      }
      return token
    },
    async session({ session, token }) {
      if (token?.role) {
        session.user.student_id = token.student_id as string // Add role to session user
        session.user.role = token.role as string // Add role to session user
      }
      return session
    },
  },
})
