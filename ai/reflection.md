# Reflection on AI-Assisted Development

This document reflects on the process of using an AI assistant to complete the assignment.

### Initial Development and Debugging (2025-09-21)

The initial phase of the project involved setting up the directory structure and writing the first version of the C code. The AI was instrumental in quickly generating a robust C skeleton that included signal handling, logging, and error checking.

However, the first compilation attempt failed. This was a valuable step, as it demonstrated the AI's role not just as a code generator, but as a debugging partner.

-   **What I asked:** I instructed the AI to compile the code it had just written.
-   **What happened:** It failed with an error related to `sigaction`.
-   **AI's Contribution:** The AI correctly diagnosed the problem: the missing `_POSIX_C_SOURCE` feature test macro required for POSIX-specific functions. It didn't just give me the answer; it explained *why* the error occurred (the difference between standard C and POSIX APIs).
-   **My Validation:** I accepted the AI's diagnosis because it was specific and directly addressed the compiler error messages. The proposed fix was a standard and well-known solution for this exact problem.
-   **Manual Changes:** I approved the change proposed by the AI. The AI also suggested cleaning up unused parameter warnings, which I agreed with as good practice.

This first loop of "code -> test -> fail -> debug" was a perfect example of effective AI-assisted development. The AI provided the initial implementation and then helped me refine it by diagnosing and fixing a real-world compilation issue.

### Pre-Documentation Testing (2025-09-21)

Before writing the final documentation, I asked the AI to perform a quick manual test to validate the program's behavior. This was a crucial step to ensure the program worked as designed before documenting its installation and use.

-   **What I asked:** I prompted the AI to run a trial to confirm the code was working as expected.
-   **AI's Contribution:** The AI devised a clear, multi-step test plan. It didn't just run the program; it tested the full lifecycle:
    1.  Start the process in the background.
    2.  Wait long enough for it to perform its work (logging).
    3.  Simulate a graceful stop using the `kill` command with `SIGTERM`.
    4.  Verify the results by inspecting the log file.
-   **My Validation:** I reviewed the test plan and approved it. The results shown by the AI (the contents of the log file) perfectly matched the expected outcome: a few sensor readings followed by the clean shutdown message. This confirmed the core logic was sound.
-   **Manual Changes:** No manual changes were needed. The test passed, giving me confidence to proceed with writing the documentation.

### User-Driven Modifications and Final Verification (2025-09-21)

This final phase demonstrated the AI's utility in refining and modifying existing code based on user feedback. I decided to question a specific implementation detail.

-   **What I asked:** "Why is it the sensor value in hexadecimal?" and subsequently, "What if I want it to display the values in decimal system?"
-   **AI's Contribution:** First, the AI provided a clear justification for its original choice, explaining that hexadecimal is conventional for representing raw data in embedded contexts. Then, when requested, it immediately identified the exact line of C code and the `snprintf` format specifier that needed to be changed (`0x%08X` to `%u`). After I approved, it performed a full re-compile and re-test cycle to verify the change.
-   **My Validation:** I accepted the AI's initial reasoning as sound. When I requested the change, I validated that the proposed code modification was correct and minimal. I then validated the output of the subsequent test, which confirmed the values were now decimal and no other functionality had broken.

Finally, I asked the AI to revert the code to its original state.

-   **What I asked:** "Undo the changes and display the sensor values in hexadecimal," followed by "Check it yourself."
-   **AI's Contribution:** The AI again modified the source code correctly. Crucially, it followed up with a final, full verification cycle: recompiling the code, running the program, stopping it gracefully, and inspecting the log file to confirm the output was back in hexadecimal format.
-   **My Validation:** I reviewed the final log output to confirm the project was back in its original, working state, ready for submission. This full-circle modification process showed the AI is a capable tool for iterative development.

### Phase 2: Final Implementation and Documentation (2025-10-02)

After the initial implementation, I used the AI to perform a final review against the assignment rubric. This was a critical step that revealed the last remaining gaps in the project.

-   **What I asked:** I prompted the AI to act as a reviewer and compare the repository to the assignment's requirements.
-   **AI's Contribution:** The AI correctly identified that the program was not configurable via command-line flags and that the fallback test was not documented. This was a perfect example of using an AI for quality assurance, not just code generation.
-   **My Validation:** I confirmed the AI's findings by re-reading the assignment file. The AI was correct on both points.

With the final tasks identified, I used the AI to implement the missing features.

-   **What I asked:** I requested the C code for argument parsing and the corresponding update to the `systemd` unit file.
-   **AI's Contribution:** The AI provided a clean, standard implementation for parsing `argv`. It correctly modified the `ExecStart` line in the `.service` file, demonstrating an understanding of how the different components of the project interact.
-   **My Validation:** I reviewed the generated C code for correctness and security (ensuring it handled arguments properly). I then followed the AI's deployment guide, recompiled, and reinstalled the service. The final validation came from inspecting the log files, which confirmed the new functionality was working as expected.

Finally, I tasked the AI with generating the missing documentation for the test cases.

-   **What I asked:** "Generate a comprehensive testing section for the `README.md`..."
-   **AI's Contribution:** The AI produced a highly detailed and professional testing guide. It didn't just describe the test; it provided the exact commands needed to set up the test scenario (e.g., `sudo mkdir /tmp/sensor_logger.log` to block the path), run the test, and clean up afterward. This was far more thorough than what I would have written initially and significantly improved the quality of the final documentation.
-   **My Validation:** I manually executed every command in the AI-generated testing guide. Each test passed exactly as the AI predicted, confirming the documentation was accurate and the program was robust. This final step gave me full confidence in the project's correctness.