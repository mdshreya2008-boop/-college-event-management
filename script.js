
function showEvents() {
    document.getElementById("events").scrollIntoView({
        behavior: "smooth"
    });
}

function selectEvent(eventName) {
    document.getElementById("eventSelect").value = eventName;

    document.getElementById("register").scrollIntoView({
        behavior: "smooth"
    });
}


// STUDENT REGISTRATION
const registrationForm = document.getElementById("registrationForm");

if (registrationForm) {

    registrationForm.addEventListener("submit", async function(event) {

        event.preventDefault();

        const formData = new FormData(this);

        const data = {
            name: formData.get("name"),
            usn: formData.get("usn"),
            email: formData.get("email"),
            event: formData.get("event")
        };

        // Save student participation details
        let students = JSON.parse(
            localStorage.getItem("collegeStudents")
        ) || [];

        students.push(data);

        localStorage.setItem(
            "collegeStudents",
            JSON.stringify(students)
        );

        // Connect to C backend
        try {

            const response = await fetch("/register", {
                method: "POST",
                headers: {
                    "Content-Type": "application/json"
                },
                body: JSON.stringify(data)
            });

            const result = await response.json();

            document.getElementById("message").innerText =
                result.message || "Registration successful!";

        } catch (error) {

            document.getElementById("message").innerText =
                "Student saved in browser storage. Backend connection failed.";

        }

        this.reset();

    });

}


// LOAD ADMIN EVENTS ON HOME PAGE
function loadCollegeEvents() {

    let events = JSON.parse(
        localStorage.getItem("collegeEvents")
    ) || [];

    const eventContainer =
        document.getElementById("dynamicEvents");

    if (!eventContainer) return;

    eventContainer.innerHTML = "";

    if (events.length === 0) {

        eventContainer.innerHTML =
            "<p>No upcoming events available.</p>";

        return;
    }

    events.forEach(function(event) {

        eventContainer.innerHTML += `
            <div class="event">
                <h3>${event.name}</h3>
                <p>Date: ${event.date}</p>
                <p>Venue: ${event.venue}</p>

                <button onclick="selectEvent('${event.name}')">
                    Register
                </button>
            </div>
        `;

    });

}

loadCollegeEvents();
