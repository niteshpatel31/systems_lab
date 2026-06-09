import java.io.File
import java.io.FileNotFoundException
import kotlin.byteArrayOf
import com.sun.org.apache.xerces.internal.impl.dv.util.HexBin
// Error Handlling through exceptions
// fun main(args: Array<String>) {
//     var some: Int = 45
//     require(some > 0) { println("Something went wrong.") }
//     println("Everything went fine.")
// }
//

fun divide(
    dividend: Int,
    divisior: Int,
): Int {
    val quotient: Int =
        try {
            dividend / divisior
        } catch (e: ArithmeticException) {
            -1
        }
    return quotient
}

fun writeToFile(
    file: File,
    data: HexBin,
) {
    try {
        println(file.toString())
    } catch (e: FileNotFoundException) {
        file.createNewFile()
    } finally {
        file.writeText(data.toString())
    }
}

// Try  Catch Block
fun main(args: Array<String>) {
    println(args.contentToString())
    println(divide(45, 0))
    println(divide(45, 2))
    writeToFile(File("examples.txt"), byteArrayOf(1, 2, 3, 4, 5, 6, 7, 8, 9, 10))
}
